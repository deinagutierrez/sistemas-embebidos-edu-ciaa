#ifndef PUERTA_H
#define PUERTA_H

#include "sapi.h"

typedef enum {
    PUERTA_CERRADA,
    PUERTA_ABRIENDO,
    PUERTA_ABIERTA,
    PUERTA_CERRANDO
} estado_puerta_t;


void PuertaInit(void);

bool_t puertaCerrada();
bool_t puertaAbierta();
bool_t alarmaEncendida();
bool_t abriendoPuerta();
bool_t cerrandoPuerta();
void aApertura(void);
void Puerta_MEF(void);
void setVelocidadPuertas(int valor);
int getVelocidadPuertas();
#endif
