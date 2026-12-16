// ================================
// Módulo encargado del despacho del ascensor
// ================================

#include "despacho.h"

#define MAX_PISOS 25  // Tamaño máximo del arreglo de pedidos

// ================================
// Variables internas
// ================================
static bool_t pedidos[MAX_PISOS] = {0};
static direccion_t direccion_actual = SUBIENDO;

static int cantidad_pisos = 0;
static int offset = 0;  // Offset para manejar subsuelos

int getCantidadPisos(){
	return cantidad_pisos;
}

int getCantidadSubsuelos(){
	return offset;
}

// ================================
// Inicialización
// ================================
void despachoInit(int cant_pisos, int cant_subsuelos) {
    //printf("Carga de cantidad de pisos: %d \n\rCantidad de subsuelos: %d\n\r", cant_pisos, cant_subsuelos);
    cantidad_pisos = cant_pisos;
    offset = cant_subsuelos;
}

// ================================
// Registro de pedidos
// ================================
void registrarPedido(int piso_real) {
    int index = piso_real + offset;

    if (index >= 0 && index < MAX_PISOS) {
        pedidos[index] = TRUE;
        printf("Pedido registrado en piso %d (index %d)\n\r", piso_real, index);
    } else {
        printf("Piso inválido: %d\n\r", piso_real);
    }
}

// ================================
// Política de despacho
// ================================
int obtenerProximoPiso(int piso_real) {
    int i;
    int piso_index = piso_real + offset;

    if (pedidos[piso_index]) return piso_real;

    if (direccion_actual == SUBIENDO) {
        for (i = piso_index + 1; i <= cantidad_pisos + offset; i++) {
            if (pedidos[i])
                return i - offset;
        }
        direccion_actual = BAJANDO;

        for (i = piso_index - 1; i >= 0; i--) {
            if (pedidos[i])
                return i - offset;
        }
    } else {
        for (i = piso_index - 1; i >= 0; i--) {
            if (pedidos[i])
                return i - offset;
        }
        direccion_actual = SUBIENDO;

        for (i = piso_index + 1; i <= cantidad_pisos + offset; i++) {
            if (pedidos[i])
                return i - offset;
        }
    }

    return piso_real;  // No hay pedidos, quedarse en el mismo piso
}

// ================================
// Determinación del próximo estado del ascensor
// ================================
estados_t2 determinarProximoEstado(int actual, int destino) {
    int actual_offset = actual + offset;
    int destino_offset = destino + offset;

    if (actual_offset == destino_offset)
        return EST_PARADO;
    else if (actual_offset > destino_offset)
        return EST_BAJAR;
    else
        return EST_SUBIR;
}

// ================================
// Funciones auxiliares
// ================================
int pisoReal(int piso) {
    return piso - offset;
}

void pedidoCompletado(int piso_real) {
    pedidos[piso_real + offset] = FALSE;
}
