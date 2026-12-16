#ifndef DESPACHO_H
#define DESPACHO_H

#include "sapi.h"
#include "ascensor.h"

typedef enum {
    SUBIENDO,
    BAJANDO
} direccion_t;

void despachoInit(int cant_pisos, int cant_subsuelos);
void registrarPedido(int piso_logico);
int obtenerProximoPiso(int piso_actual);
estados_t2 determinarProximoEstado(int piso_actual, int piso_destino);
int pisoReal(int piso);
void pedidoCompletado(int indice);
int getCantidadPisos();
int getCantidadSubsuelos();


#endif
