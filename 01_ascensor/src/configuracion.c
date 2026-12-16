// =======================================
// Módulo: Menú de configuración por UART para el ascensor
// =======================================

#include "configuracion.h"
#include <string.h>
#include <stdlib.h>
#include "despacho.h"
#include "puerta.h"
#include "ascensor.h"

// Estados del menú de configuración
typedef enum {
    ESTADO_MENU_PRINCIPAL,
    ESTADO_CONFIGURAR_VELOCIDAD,
    ESTADO_CONFIGURAR_PISOS,
    ESTADO_CONFIGURAR_SUBSUELOS,
    ESTADO_CONFIGURAR_PUERTAS,
    ESTADO_SALIR
} EstadoConfiguracion;

// Prototipos
static int leerNumeroPorUART(int min, int max);
static void cargarConfiguracion(int velocidad, int velocidad_puertas, int cantidad_pisos, int cantidad_subsuelos);

// =======================================
// Menú de configuración por UART
// =======================================
void MenuConfiguracionAscensor_MEF() {
    EstadoConfiguracion estado = ESTADO_MENU_PRINCIPAL;
    uint8_t bufferUART;
    char mensaje[64];

    // Valores actuales
    int velocidad = getVelocidadAscensor();
    int velocidad_puertas = getVelocidadPuertas();
    int pisos = getCantidadPisos();
    int subsuelos = getCantidadSubsuelos();
    bool_t salir = FALSE;


    uartWriteString(UART_USB, "\n\r===== SISTEMA DE CONFIGURACION DEL ASCENSOR =====\r\n");

    while (!salir) {
        switch (estado) {
        case ESTADO_MENU_PRINCIPAL:
        	uartWriteString(UART_USB,"\n\r\t- CONFIGURACION ACTUAL -\r\n");

        	sprintf(mensaje, "Velocidad Ascensor: %d s\r\n", velocidad);
        	uartWriteString(UART_USB, mensaje);

        	sprintf(mensaje,"Velocidad Puertas: %d s\r\n", velocidad_puertas);
        	uartWriteString(UART_USB, mensaje);

        	sprintf(mensaje,"Cantidad de pisos: %d\r\n", pisos);
        	uartWriteString(UART_USB, mensaje);

        	sprintf(mensaje,"Cantidad de subsuelos: %d\r\n", subsuelos);
        	uartWriteString(UART_USB, mensaje);

        	uartWriteString(UART_USB,"\n\r\n\r Configurar el sistema \r\n");

            uartWriteString(UART_USB, "\r\nSeleccione una opcion:\r\n");
            uartWriteString(UART_USB, "1. Configurar velocidad de movimiento entre pisos\r\n");
            uartWriteString(UART_USB, "2. Configurar velocidad de apertura y cierre de puertas\r\n");
            uartWriteString(UART_USB, "3. Configurar cantidad de pisos (1 a 20)\r\n");
            uartWriteString(UART_USB, "4. Configurar cantidad de subsuelos (1 a 5)\r\n");
            uartWriteString(UART_USB, "5. Guardar y Salir del modo configuracion\r\n");
            uartWriteString(UART_USB, "Opcion: ");

            bufferUART = 0xFF;
            while (!uartReadByte(UART_USB, &bufferUART));

            switch (bufferUART) {
            case '1': estado = ESTADO_CONFIGURAR_VELOCIDAD; break;
            case '2': estado = ESTADO_CONFIGURAR_PUERTAS; break;
            case '3': estado = ESTADO_CONFIGURAR_PISOS; break;
            case '4': estado = ESTADO_CONFIGURAR_SUBSUELOS; break;
            case '5': estado = ESTADO_SALIR; break;
            default:
                uartWriteString(UART_USB, "\r\nOpcion invalida. Intente nuevamente.\r\n");
                break;
            }
            break;

        case ESTADO_CONFIGURAR_VELOCIDAD:
            uartWriteString(UART_USB, "\r\nIngrese velocidad (1 a 5)s: ");
            velocidad = leerNumeroPorUART(1, 5);
            estado = ESTADO_MENU_PRINCIPAL;
            break;

        case ESTADO_CONFIGURAR_PISOS:
            uartWriteString(UART_USB, "\r\nIngrese cantidad de pisos (1 a 20): ");
            pisos = leerNumeroPorUART(1, 20);
            estado = ESTADO_MENU_PRINCIPAL;
            break;

        case ESTADO_CONFIGURAR_SUBSUELOS:
            uartWriteString(UART_USB, "\r\nIngrese cantidad de subsuelos (1 a 5): ");
            subsuelos = leerNumeroPorUART(1, 5);
            estado = ESTADO_MENU_PRINCIPAL;
            break;

        case ESTADO_CONFIGURAR_PUERTAS:
            uartWriteString(UART_USB, "\r\nIngrese velocidad de apertura/cierre de puertas (1 a 5)s: ");
            velocidad_puertas = leerNumeroPorUART(1, 5);

            estado = ESTADO_MENU_PRINCIPAL;
            break;

        case ESTADO_SALIR:
            uartWriteString(UART_USB, "\r\nSaliendo del modo configuracion...\r\n");
            cargarConfiguracion(velocidad, velocidad_puertas, pisos, subsuelos);
            salir = true;
            break;
        }
    }
}

// =======================================
// Aplicación de parámetros configurados
// =======================================
void cargarConfiguracion(int velocidad, int velocidad_puertas, int cantidad_pisos, int cantidad_subsuelos) {
    setVelocidadAscensor(velocidad);
    setVelocidadPuertas(velocidad_puertas);
    despachoInit(cantidad_pisos, cantidad_subsuelos);
}

// =======================================
// Lectura segura de número por UART
// =======================================
int leerNumeroPorUART(int min, int max) {
    uint8_t bufferUART;
    char bufferNum[10];
    int index = 0, valor = -1;

    while (1) {
        index = 0;
        memset(bufferNum, 0, sizeof(bufferNum));

        while (1) {
            while (!uartReadByte(UART_USB, &bufferUART));
            if (bufferUART == '\r') break;
            if (bufferUART >= '0' && bufferUART <= '9' && index < sizeof(bufferNum) - 1) {
                uartWriteByte(UART_USB, bufferUART);
                bufferNum[index++] = bufferUART;
            }
        }

        valor = atoi(bufferNum);
        if (valor >= min && valor <= max) {
            break;
        } else {
            uartWriteString(UART_USB, "\r\nValor invalido. Intente nuevamente: ");
        }
    }
    return valor;
}
