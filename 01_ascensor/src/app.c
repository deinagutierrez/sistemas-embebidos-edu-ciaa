// Inclusión de cabeceras necesarias para cada componente del sistema
#include "app.h"
#include "lcd.h"
#include "led.h"
#include "teclado.h"
#include "configuracion.h"
#include "despacho.h"
#include "ingreso_piso.h"
#include "boton.h"
#include "puerta.h"

// Variable estática que mantiene el estado general del sistema (Operando o Configuración)
static estados_t1 estado_general;

// Prototipos de funciones utilizadas en este archivo
void Init_MEF(void);
void lecturaDatos(void);
estados_t1 getEstadoGeneral();
bool_t estaOperando();
bool_t flag_mantenimiento; // Flag que indica si se debe pasar a modo mantenimiento/configuración
void actualizarEstadoGeneral(void);

// Función principal del programa
void main(void)
{
    Init_MEF();  // Inicializa el sistema

    while (1)
    {
        leds_MEF();                            // LEDs
        ActualizarMefButton();                 // Botón
        Puerta_MEF();                          // Puerta
        lecturaDatos();                        // Lectura de teclado
        lcdMostrarEstadoYPiso(getEstadoAscensor(), getPisoActual()); // LCD

        actualizarEstadoGeneral();             // Lógica de MEF General
    }
}

// Lógica de la MEF
void actualizarEstadoGeneral(void) {
    switch (estado_general)
    {
    case EST_OPERANDO:
        funcionamientoAscensor_MEF(); // Lógica principal

        // Si se activó el mantenimiento y el ascensor está detenido en planta baja
        if (flag_mantenimiento && getPisoActual() == 0 && ascensorDetenido()){
        	estado_general = EST_CONFIGURACION;		// Ir a configuración
            flag_mantenimiento = FALSE;             // Se limpia el flag de mantenimiento
        }

        break;

    case EST_CONFIGURACION:
        lcdMostrarFueraDeServicio();            // Aviso al usuario
        MenuConfiguracionAscensor_MEF();        // Menú de configuración
        estado_general = EST_OPERANDO;          // Vuelve a modo normal
        break;
    }
}


// Devuelve el estado general actual del sistema
estados_t1 getEstadoGeneral() {
	return estado_general;
}

// Devuelve verdadero si el sistema está en modo operativo
bool_t estaOperando() {
	return (estado_general == EST_OPERANDO);
}

// Inicialización de todo el sistema y sus componentes
void Init_MEF(void)
{
    boardConfig();                         // Inicializa la placa
    uartConfig(UART_USB, 115200);          // Configura UART para mensajes de depuración y configuración

    InitMefButton();                       // Inicializa la MEF del botón
    InitTecado();                          // Inicializa el teclado
    lcdAscensorInit();                     // Inicializa la pantalla LCD
    despachoInit(20, 3);                   // Inicializa el módulo de despacho (20 pisos, 3 subsuelos)
    PuertaInit();                          // Inicializa la puerta
    setVelocidadAscensor(1);               // Configura la velocidad inicial del ascensor

    estado_general = EST_OPERANDO;         // Estado inicial: operando
    flag_mantenimiento = FALSE;            // No está en mantenimiento inicialmente
}

// Lectura del teclado y procesamiento del ingreso de pisos
void lecturaDatos(void)
{
    int tecla = controladorTeclado();          // Lee la tecla presionada
    ingresoPisoActualizar(tecla);              // Acumula dígitos hasta tener un piso válido

    if (ingresoPisoDisponible())               // Si ya se ingresó un piso completo
    {
        int piso_real = ingresoPisoObtener();  // Obtiene el piso (puede ser negativo si es subsuelo)

        if (piso_real == 99)                   // Clave especial para activar mantenimiento
        {
        	flag_mantenimiento = TRUE;
        	if (getPisoActual() != 0){ 		   //Si el piso actual no es planta baja
        		registrarPedido(0);			   // Forzar pedido a planta baja
        	}
        }
        else
        {
            registrarPedido(piso_real);        // Registra el pedido en el módulo de despacho
            lcdActualizarIngreso(piso_real);   // Muestra el piso ingresado en el LCD
        }

    }
}
