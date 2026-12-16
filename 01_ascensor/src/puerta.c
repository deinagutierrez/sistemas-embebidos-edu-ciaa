// ================================
// Módulo de control de la puerta
// ================================

#include "puerta.h"
#include "boton.h"
#include "led.h"
#include <stdio.h>

// ================================
// Variables internas
// ================================
static estado_puerta_t estado_puerta = PUERTA_CERRADA;
static delay_t delay_puerta;
static bool_t sApertura = FALSE;
static bool_t sAbriendo = FALSE;
static bool_t sCerrando = FALSE;
static bool_t sAlarma = FALSE;
static bool_t t1Extendido = FALSE;
static int velocidad_puertas_ascensor = 2;
static int contadorTec1 = 0;

// ================================
// Inicialización
// ================================
void PuertaInit(void) {
    estado_puerta = PUERTA_CERRADA;
    delayInit(&delay_puerta, velocidad_puertas_ascensor * 1000);
    sApertura = FALSE;
    sAbriendo = FALSE;
    sCerrando = FALSE;
    sAlarma = FALSE;
    t1Extendido = FALSE;
    contadorTec1 = 0;

    printf("Puerta inicializada. Estado: CERRADA\n");
}

void setVelocidadPuertas(int valor) {
    velocidad_puertas_ascensor = valor;
    //printf("Velocidad de puertas actualizada a %d segundos\n\r", valor);
}

int getVelocidadPuertas(){
	return velocidad_puertas_ascensor;
}

void aApertura(void) {
    sApertura = TRUE;
    printf("Solicitud de apertura recibida\n\r");
}

// ================================
// Consultas
// ================================
bool_t puertaCerrada()      { return (estado_puerta == PUERTA_CERRADA); }
bool_t puertaAbierta()     { return (estado_puerta == PUERTA_ABIERTA); }
bool_t alarmaEncendida()   { return sAlarma; }
bool_t abriendoPuerta()    { return (estado_puerta == PUERTA_ABRIENDO); }
bool_t cerrandoPuerta()    { return (estado_puerta == PUERTA_CERRANDO); }

// ================================
// MEF de la puerta
// ================================
void Puerta_MEF(void) {
    switch (estado_puerta) {

        case PUERTA_CERRADA:
            sCerrando = FALSE;
            if (sApertura) {
                estado_puerta = PUERTA_ABRIENDO;
                sAbriendo = TRUE;
                delayInit(&delay_puerta, velocidad_puertas_ascensor * 1000);
                printf("ABRIENDO Puerta\n\r");
            }
            break;

        case PUERTA_ABRIENDO:
            if (delayRead(&delay_puerta)) {
                estado_puerta = PUERTA_ABIERTA;
                sAbriendo = FALSE;
                delayInit(&delay_puerta, velocidad_puertas_ascensor * 1000);
                contadorTec1 = 0;
                t1Extendido = FALSE;
                printf("Puerta ABIERTA\n\r");
            }
            break;

        case PUERTA_ABIERTA:
            if (getFlagTEC1()) {
                delayInit(&delay_puerta, velocidad_puertas_ascensor * 1000);
                sAlarma = TRUE;
            } else if (delayRead(&delay_puerta)) {
                estado_puerta = PUERTA_CERRANDO;
                sCerrando = TRUE;
                delayInit(&delay_puerta, velocidad_puertas_ascensor * 1000);
                printf("CERRANDO Puerta\n\r");
            }
            break;

        case PUERTA_CERRANDO:
            if (getFlagTEC1()) {
                printf("ABRIENDO Puerta\n\r");
                estado_puerta = PUERTA_ABIERTA;
            } else if (delayRead(&delay_puerta)) {
                estado_puerta = PUERTA_CERRADA;
                sCerrando = FALSE;
                sApertura = FALSE;
                if (sAlarma) {
                    sAlarma = FALSE;
                    printf("Alarma reseteada\n\r");
                }
                printf("Puerta CERRADA\n\r");
            }
            break;

        default:
            estado_puerta = PUERTA_CERRADA;
            printf("Error: Estado desconocido. Reiniciando a CERRADA\n\r");
            break;
    }
}
