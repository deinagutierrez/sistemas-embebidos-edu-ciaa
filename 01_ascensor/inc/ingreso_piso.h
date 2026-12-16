
#ifndef INGRESO_PISO_H
#define INGRESO_PISO_H
#include "sapi.h"
void ingresoPisoInit(void);
void ingresoPisoActualizar(int tecla);
bool_t ingresoPisoDisponible(void);
int ingresoPisoObtener(void);
void ingresoPisoReset(void);

#endif
