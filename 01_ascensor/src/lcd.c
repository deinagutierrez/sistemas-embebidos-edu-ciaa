// ================================
// Módulo de visualización en LCD
// ================================

#include "lcd.h"
#include "sapi.h"

// ================================
// Variables internas
// ================================
static delay_t delayLCD;
static int piso_ingresado;
static bool_t flag_ingreso = FALSE;

// ================================
// Caracteres personalizados
// ================================
// Caracter personalizado ↑ (flecha arriba)
const char flechaUp[8] = {
    0b00100,
    0b01110,
    0b10101,
    0b00100,
    0b00100,
    0b00100,
    0b00100,
    0b00000
 };
 
 // Caracter personalizado ↓ (flecha abajo)
 const char flechaDown[8] = {
    0b00100,
    0b00100,
    0b00100,
    0b00100,
    0b10101,
    0b01110,
    0b00100,
    0b00000
 };
 
 // Caracter personalizado – (línea para 'Parado')
 const char lineaMed[8] = {
    0b00000,
    0b00000,
    0b00000,
    0b11111,
    0b00000,
    0b00000,
    0b00000,
    0b00000
 };
 
 enum {
    CHAR_FLECHA_UP = 0,
    CHAR_FLECHA_DOWN,
    CHAR_LINEA
 };
 
 
// ================================
// Inicialización del LCD
// ================================
void lcdAscensorInit(void) {
    lcdInit(16, 2, 5, 8);
    lcdCreateChar(CHAR_FLECHA_UP, flechaUp);
    lcdCreateChar(CHAR_FLECHA_DOWN, flechaDown);
    lcdCreateChar(CHAR_LINEA, lineaMed);
    lcdCursorSet(LCD_CURSOR_OFF);
    lcdClear();
    delayInit(&delayLCD, 500);
}

// ================================
// Mostrar estado y piso actual
// ================================
void lcdMostrarEstadoYPiso(estados_t2 estado, int pisoActual) {
    if (delayRead(&delayLCD)) {
        lcdClear();

        // Línea 1: Estado del ascensor
        lcdGoToXY(0, 0);
        lcdSendStringRaw("Estado: ");
        switch (estado) {
            case EST_SUBIR:
                lcdData(CHAR_FLECHA_UP);
                lcdSendStringRaw(" Sube");
                break;
            case EST_BAJAR:
                lcdData(CHAR_FLECHA_DOWN);
                lcdSendStringRaw(" Baja");
                break;
            case EST_PARADO:
                lcdData(CHAR_LINEA);
                lcdSendStringRaw(" Parado");
                break;
        }

        // Línea 2: Piso actual e ingreso
        lcdGoToXY(0, 1);
        char buffer[17];
        if (flag_ingreso) {
            sprintf(buffer, "Piso:%2d In:%3d", pisoActual, piso_ingresado);
        } else {
            sprintf(buffer, "Piso:%2d In:      ", pisoActual);
        }
        lcdSendStringRaw(buffer);

        delayInit(&delayLCD, 500);  // Reinicia delay
    }
}

// ================================
// Actualización de ingreso mostrado
// ================================
void lcdActualizarIngreso(int ingreso) {
    piso_ingresado = ingreso;
    flag_ingreso = TRUE;
}

void lcdBorrarIngreso(void) {
    piso_ingresado = 0;
    flag_ingreso = FALSE;
}

// ================================
// Mensaje de fuera de servicio
// ================================
void lcdMostrarFueraDeServicio(void) {
    lcdClear();
    lcdGoToXY(0, 0);
    lcdSendStringRaw(" ASCENSOR FUERA ");
    lcdGoToXY(0, 1);
    lcdSendStringRaw("   DE SERVICIO  ");
}
