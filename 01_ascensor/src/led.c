// ================================
// Módulo de control de LEDs
// ================================

#include "led.h"
#include "sapi.h"
#include "app.h"
#include "ascensor.h"
#include "puerta.h"

// ================================
// Máquina de control de LEDs
// ================================
void leds_MEF(void) {

    // ========================
    // LED RGB (estado general)
    // ========================
    if (alarmaEncendida()) {
        gpioWrite(LEDR, ON);   // Alarma: rojo
        gpioWrite(LEDG, OFF);
        gpioWrite(LEDB, OFF);
    }
    else if (puertaAbierta()) {
        gpioWrite(LEDR, OFF);
        gpioWrite(LEDG, ON);   // Puerta abierta: verde
        gpioWrite(LEDB, OFF);
    }
    else if (estaOperando()) {
        gpioWrite(LEDR, OFF);
        gpioWrite(LEDG, OFF);
        gpioWrite(LEDB, ON);   // Operando: azul
    }
    else {
        gpioWrite(LEDR, ON);   // Modo Configuración: rojo + verde = amarillo
        gpioWrite(LEDG, ON);
        gpioWrite(LEDB, OFF);
    }

    // ========================
    // LED1 = apertura
    // LED2 = cierre
    // LED3 = detenido y operando
    // ========================
    gpioWrite(LED1, abriendoPuerta());
    gpioWrite(LED2, cerrandoPuerta());
    gpioWrite(LED3, estaOperando() && ascensorDetenido());
}
