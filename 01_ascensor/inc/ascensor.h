#ifndef ASCENSOR_H
#define ASCENSOR_H


typedef enum {EST_SUBIR, EST_BAJAR, EST_PARADO } estados_t2;

void setVelocidadAscensor(int valor);
int getVelocidadAscensor();
void funcionamientoAscensor_MEF();
estados_t2 getEstadoAscensor();
bool_t ascensorDetenido();
int getPisoActual();
#endif
