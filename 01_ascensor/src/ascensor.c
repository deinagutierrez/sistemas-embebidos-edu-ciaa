#include "sapi.h"
#include "ascensor.h"
#include "despacho.h"
#include "puerta.h"

// ================================
// Variables globales
// ================================
static int piso_actual = 0;
static int piso_proximo = 0;
static int velocidad_ascensor = 1;

//static bool_t puerta_abierta = FALSE;

static estados_t2 estado_anterior;
static estados_t2 estado_actual;

// ================================
// Delays
// ================================
static delay_t delaySubir;
static delay_t delayBajar;

// ================================
// Funciones auxiliares
// ================================

// Establece la velocidad del ascensor
void setVelocidadAscensor(int valor) {
    velocidad_ascensor = valor;
}

int getVelocidadAscensor() {
    return velocidad_ascensor;
}

// Devuelve el estado actual del ascensor
estados_t2 getEstadoAscensor() {
    return estado_actual;
}

// Indica si el ascensor está detenido
bool_t ascensorDetenido() {
    return (estado_actual == EST_PARADO);
}

// Devuelve el piso actual del ascensor
int getPisoActual() {
    return piso_actual;
}

// ================================
// Máquina de Estados del Ascensor
// ================================

void funcionamientoAscensor_MEF() {

    // Solo si la puerta está cerrada se puede mover el ascensor
    if (puertaCerrada()) {
        piso_proximo = obtenerProximoPiso(piso_actual);
    }

    // Guardar estado anterior y calcular el nuevo
    estado_anterior = estado_actual;
    estado_actual = determinarProximoEstado(piso_actual, piso_proximo);

    switch (estado_actual) {

        // ========================
        // Estado PARADO
        // ========================
        case EST_PARADO:
            if (estado_anterior != estado_actual) {
                printf("\n\rEstado PARADO (piso %d)\n\r", piso_actual);
                aApertura();  // Abrir la puerta
            }

            pedidoCompletado(piso_actual); // Marcar pedido como atendido
            break;

        // ========================
        // Estado SUBIR
        // ========================
        case EST_SUBIR:
            if (estado_anterior != estado_actual) {
                delayInit(&delaySubir, velocidad_ascensor * 1000);
                printf("\n\rEstado SUBIR a piso %d\n\r", pisoReal(piso_proximo));
            }
            else if (delayRead(&delaySubir)) {
                piso_actual++;
            }
            break;

        // ========================
        // Estado BAJAR
        // ========================
        case EST_BAJAR:
            if (estado_anterior != estado_actual) {
                delayInit(&delayBajar, velocidad_ascensor * 1000);
                printf("\n\rEstado BAJAR a piso %d\n\r", pisoReal(piso_proximo));
            }
            else if (delayRead(&delayBajar)) {
                piso_actual--;
            }
            break;
    }
}
