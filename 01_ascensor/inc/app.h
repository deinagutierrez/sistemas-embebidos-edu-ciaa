#ifndef APP_H
#define APP_H

#include "sapi.h"

typedef enum {EST_OPERANDO, EST_CONFIGURACION } estados_t1;
estados_t1 getEstadoGeneral();
bool_t estaOperando();
#endif
