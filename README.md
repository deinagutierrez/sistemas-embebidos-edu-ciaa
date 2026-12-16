# Sistemas Embebidos — EDU-CIAA

Proyectos realizados durante el cursado de la materia *Sistemas Embebidos* (UNSL). Se trabajó con la placa **EDU-CIAA-NXP** (microcontrolador LPC4337), programada en **C** con la biblioteca **sAPI** y **LPCOpen**.

En ambos proyectos el diseño se basa en **máquinas de estados finitos (MEF)** no bloqueantes: cada módulo expone una función de actualización que se invoca periódicamente desde el lazo principal, sin usar esperas bloqueantes.

## Proyectos

### [`01_ascensor/`](01_ascensor/) — Controlador de ascensor
Simulación de un ascensor de hasta 20 pisos y 3 subsuelos (valores configurables).

- **Teclado matricial 4x4** con antirrebote para ingresar el piso de destino (`A` registra el pedido, `B` borra, `-` marca subsuelo).
- **Despacho** de pedidos: atiende primero los pedidos en el sentido de marcha y luego invierte la dirección.
- **MEF del ascensor** (parado / subiendo / bajando) y **MEF de la puerta** (apertura, cierre, alarma).
- **LCD** (HD44780 por I2C con PCF8574T) que muestra el estado y el piso actual, con caracteres personalizados (flechas).
- **LEDs** de la placa que indican alarma, puerta abierta, operación normal y modo configuración.
- **Modo mantenimiento/configuración** por UART (115200 baud): se activa ingresando `99`, el ascensor baja a planta baja y permite ajustar velocidad del ascensor, velocidad de puertas, cantidad de pisos y de subsuelos.
- `Ascensor-Statechart.pdf`: diagrama de estados del diseño.

Estructura: `src/` (fuentes), `inc/` (cabeceras) y `config.mk` (opciones de compilación: sAPI + LPCOpen).

### [`02_pesado_preciso/`](02_pesado_preciso/) — Control de tolva y balanza (pesado de sustancias)
Control de un sistema de pesado con dos compuertas y un basculante, mediante una MEF con los estados *espera/carga*, *pesado*, *vaciado*, *error* y *apagado*. El sistema inicia apagado y se puede llegar al estado de error por una parada manual o cuando vence el temporizador de una etapa sin que ocurra el evento esperado.

- Los tiempos de cada etapa los marca el **Timer0** del LPC4337 con interrupción por *match*.
- Los 4 pulsadores de la placa (con antirrebote por MEF en `src/button.c`) simulan los eventos del proceso: encendido/apagado, parada, rearme y carga.
- Los LEDs de la placa indican el estado de la máquina.
- `Statechart-Pesado-de-sustancias.pdf`: diagrama de estados del diseño.

Estructura: `src/` (fuentes) e `inc/` (cabeceras).

## Compilación
Los proyectos están pensados para compilarse dentro de un proyecto del framework de la EDU-CIAA (sAPI + LPCOpen), copiando las carpetas `src/` e `inc/` de cada proyecto al proyecto correspondiente.
