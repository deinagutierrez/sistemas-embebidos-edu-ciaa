#include "button.h"
#include "sapi.h"

#define cDelayDebounce 80
#define cNUM_TEC 4

typedef enum {
	EST_WAIT,
	EST_DEBOUNCE,
	EST_PRESS
} est_act_button_t;

typedef struct {
	est_act_button_t estado;
	gpioMap_t tecla;
	delay_t delay;
} button_ctl_t;

static button_ctl_t btn_tec[] = {
	{EST_WAIT, TEC1},
	{EST_WAIT, TEC2},
	{EST_WAIT, TEC3},
	{EST_WAIT, TEC4}
};

//bool_t state_tec[cNUM_TEC] = {FALSE, FALSE, FALSE, FALSE};

/* Flags globales */
extern bool_t flag_btn_TEC1;
extern bool_t flag_btn_TEC2;
extern bool_t flag_btn_TEC3;
extern bool_t flag_btn_TEC4;

/*
static bool_t* flags[] = {
	&flag_btn_TEC1,
	&flag_btn_TEC2,
	&flag_btn_TEC3,
	&flag_btn_TEC4
};
*/

int InitMefButton(void)
{
	for (int i = 0; i < cNUM_TEC ; i++) {
		gpioInit(btn_tec[i].tecla, GPIO_INPUT);
		delayInit(&btn_tec[i].delay, cDelayDebounce);
		btn_tec[i].estado = EST_WAIT;
	}

	return 1;
}

int ActualizarMefButton(void)
{
	for (int i = 0; i < cNUM_TEC; i++) {
		switch (btn_tec[i].estado) {

			case EST_WAIT:
				if (!gpioRead(btn_tec[i].tecla)) {
					btn_tec[i].estado = EST_DEBOUNCE;
					delayRead(&btn_tec[i].delay);
				}
				break;

			case EST_DEBOUNCE:
				if (delayRead(&btn_tec[i].delay)) {
					if (!gpioRead(btn_tec[i].tecla)) {
						btn_tec[i].estado = EST_PRESS;
						//*flags[i] = TRUE;

						switch(i) {
							case 0 : flag_btn_TEC1 =TRUE; break;
							case 1 : flag_btn_TEC2 =TRUE; break;
							case 2 : flag_btn_TEC3 =TRUE; break;
							case 3 : flag_btn_TEC4 =TRUE; break;
							}

					} else {
						btn_tec[i].estado = EST_WAIT;
					}
				}
				break;

			case EST_PRESS:
				if (gpioRead(btn_tec[i].tecla)) {
					btn_tec[i].estado = EST_WAIT;

				}
				break;
		}
	}

	return 1;
}
