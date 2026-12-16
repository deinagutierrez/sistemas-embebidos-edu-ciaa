// teclado.h
#ifndef TECLADO_H
#define TECLADO_H

#include "sapi.h"

// Inicializa los pines y temporizadores del teclado
void InitTecado(void);

// Controla la MEF del teclado y devuelve la tecla presionada (o -2 si no hay nueva tecla)
int controladorTeclado(void);

#endif // TECLADO_H
