// =======================================
// Módulo: Controlador de teclado matricial 4x4 con antirrebote
// =======================================

#include "sapi.h"
#include "chip.h"
#include "board.h"

// Pines de filas y columnas
uint8_t TecladoPinesFilas[4] = { RS232_TXD, CAN_RD, CAN_TD, T_COL1 };
uint8_t TecladoPinesColumnas[4] = { T_FIL0, T_FIL3, T_FIL2, T_COL0 };

// Estados internos de la MEF del teclado
typedef enum {
    ESPERAR,
    ANTIREBOTE,
    EXITO
} estado_t;

static estado_t estado_actual = ESPERAR;
static uint32_t contador_fila = 0;
static uint32_t contador_kp = 0;
static uint8_t fila_activa = 0;

// Constantes de tiempo
#define TIME_TECLADO_MS     40
#define TIME_ANTIREBOTE_MS  80

// Delays no bloqueantes
static delay_t delayAntirrebote;
static delay_t delayTeclado;

// Conversión de índice a carácter
static int8_t indiceACaracter[] = {
    '1', '2', '3', 'A',
    '4', '5', '6', 'B',
    '7', '8', '9', 'C',
    '-', '0', '-', 'D'
};

// Variables de salida
static bool_t ready = false;
static int8_t tecla_presionada = -1;

// =======================================
// Inicialización del teclado
// =======================================
void InitTecado(void) {
    for (int pin = 0; pin < 4; pin++) {
        gpioInit(TecladoPinesFilas[pin], GPIO_OUTPUT);
        gpioWrite(TecladoPinesFilas[pin], ON);

        gpioInit(TecladoPinesColumnas[pin], GPIO_INPUT_PULLUP);
    }
    delayInit(&delayTeclado, TIME_TECLADO_MS);
}

// =======================================
// Escaneo del teclado
// =======================================
int8_t escanearTeclado(void) {
    for (int f = 0; f < 4; f++) {
        for (int i = 0; i < 4; i++)
            gpioWrite(TecladoPinesFilas[i], ON);

        gpioWrite(TecladoPinesFilas[f], OFF);

        for (int c = 0; c < 4; c++) {
            if (gpioRead(TecladoPinesColumnas[c]) == OFF) {
                return indiceACaracter[4 * f + c];
            }
        }
    }
    return -2;
}

// =======================================
// Máquina de Estados Finita del Teclado
// =======================================
void UpdateTecadoMEF(void) {
    tecla_presionada = escanearTeclado();

    switch (estado_actual) {
    case ESPERAR:
        ready = false;
        if (tecla_presionada != -2) {
            estado_actual = ANTIREBOTE;
            delayInit(&delayAntirrebote, TIME_ANTIREBOTE_MS);
        }
        break;

    case ANTIREBOTE:
        if (tecla_presionada != -2) {
            if (delayRead(&delayAntirrebote)) {
                ready = TRUE;
                estado_actual = EXITO;
            }
        } else {
            estado_actual = ESPERAR;
        }
        break;

    case EXITO:
        if (tecla_presionada == -2) {
            estado_actual = ESPERAR;
        }
        break;
    }
}

// =======================================
// Controlador principal del teclado
// =======================================
int controladorTeclado() {
    if (delayRead(&delayTeclado)) {
        UpdateTecadoMEF();
        if (ready) {
            // printf("\n\rTecla presionada: %c \n\r", tecla_presionada);
            ready = FALSE;
            fflush(stdout);
            return tecla_presionada;
        }
    }
    return -2;
}


/*TEST DE TECLADO*/
/*
int main(void){
    boardConfig();

    InitTecado(); // ponerlo en la funcion principal

    gpioConfig(LEDG,GPIO_OUTPUT);
    gpioConfig(LED1,GPIO_OUTPUT);
    gpioWrite(LED1, ON);

    delayInit(&delayTeclado,TIME_TECLADO_MS ); // delay no bloqueante para teclado

    while(TRUE) {
    	gpioWrite(LEDG, OFF);
        if(delayRead(&delayTeclado)) {
            UpdateTecadoMEF();
            if(ready) {
                printf("\n\rTecla presionada: %d", tecla_presionada);
                ready = FALSE; // reinicia la señal
                fflush(stdout);
                //gpioWrite(LEDG, ON);
                //delay(1000);

            }
        }
    }
    return 0;
}
*/
