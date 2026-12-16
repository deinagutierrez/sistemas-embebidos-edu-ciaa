// mod_lcd.h
#ifndef MOD_LCD_H
#define MOD_LCD_H

//#include <stdint.h>
#include "lcd.h"
#include "app.h"
#include "sapi.h"
#include "ascensor.h"
// Inicializa el LCD
void lcdAscensorInit(void);

// Muestra el estado actual y el piso
void lcdMostrarEstadoYPiso(estados_t2 estado, int pisoActual);

// Actualiza la parte del ingreso en pantalla
void lcdActualizarIngreso(int ingreso);

// Muestra pantalla de configuración
void lcdMostrarFueraDeServicio(void);

// Borra el dato ingresado por el teclado
void lcdBorrarIngreso(void);
// Muestra el valor ingresado por teclado
void lcdActualizarIngreso(int ingreso);

#endif // MOD_LCD_H
