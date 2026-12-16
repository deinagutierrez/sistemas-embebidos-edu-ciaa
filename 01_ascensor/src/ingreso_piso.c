// ================================
// Módulo de ingreso de pisos
// ================================

// Teclado 4x4
/*	1	2	3	A
 * 	4	5	6	B
 * 	7	8	9	x
 * 	-	0	-	x
 *
 *  A = registrar pedido
 * 	B = Borrar piso ingresado
 * 	- = marca subsuelo
 * 	x = no especificado, no se toma en cuenta
 *
 * */


#include "ingreso_piso.h"
#include "lcd.h"

// ================================
// Variables internas
// ================================
static int valor_registrado = 0;
static bool_t es_subsuelo = FALSE;
static bool_t disponible = FALSE;

// ================================
// Inicialización
// ================================
void ingresoPisoInit(void) {
    valor_registrado = 0;
    es_subsuelo = FALSE;
    disponible = FALSE;
}

// ================================
// Actualización de ingreso por teclado
// ================================
void ingresoPisoActualizar(int tecla) {
    if (tecla == -2) return;  // Nada nuevo

    printf("Lectura de teclado = %c \n\r", tecla);

    if (tecla == 'A') {
        disponible = TRUE;
        lcdBorrarIngreso();
    }
    else if (tecla == 'B') {
        valor_registrado = 0;
        es_subsuelo = FALSE;
        disponible = FALSE;
        lcdBorrarIngreso();
    }
    else if (tecla == '-') {
        es_subsuelo = TRUE;
        lcdActualizarIngreso(valor_registrado);
    }
    else if (tecla >= '0' && tecla <= '9') {
        lcdBorrarIngreso(); // Limpiar antes de actualizar
        valor_registrado = valor_registrado * 10 + (tecla - '0');

        if (es_subsuelo)
            valor_registrado = -valor_registrado;

        lcdActualizarIngreso(valor_registrado);
    }
}

// ================================
// Consultas y obtención de piso
// ================================
bool_t ingresoPisoDisponible(void) {
    return disponible;
}

int ingresoPisoObtener(void) {
    disponible = FALSE;
    int piso = valor_registrado;
    valor_registrado = 0;
    es_subsuelo = FALSE;
    return piso;
}

void ingresoPisoReset(void) {
    valor_registrado = 0;
    es_subsuelo = FALSE;
    disponible = FALSE;
}
