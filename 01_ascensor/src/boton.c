#include "boton.h"

#define cDelayDebounce 80
#define cNUM_TEC 4

typedef enum
{
    EST_WAIT,
    EST_DEBOUNCE,
    EST_PRESS
} est_act_button_t;

typedef struct
{
    est_act_button_t estado;
    gpioMap_t tecla;
    delay_t delay;
} button_ctl_t;

static button_ctl_t btn_tec[] = {
    {EST_WAIT, TEC1},
    {EST_WAIT, TEC2},
    {EST_WAIT, TEC3},
    {EST_WAIT, TEC4}};

/* Flags globales */
static bool_t flag_btn_TEC1;
//static bool_t flag_btn_TEC2;
//static bool_t flag_btn_TEC3;
//static bool_t flag_btn_TEC4;

bool_t getFlagTEC1(){
	return flag_btn_TEC1;
}

int InitMefButton(void)
{
    for (int i = 0; i < cNUM_TEC; i++)
    {
        gpioInit(btn_tec[i].tecla, GPIO_INPUT);
        delayInit(&btn_tec[i].delay, cDelayDebounce);
        btn_tec[i].estado = EST_WAIT;
    }

    return 1;
}

void ActualizarMefButton(void)
{
    for (int i = 0; i < cNUM_TEC; i++)
    {
        switch (btn_tec[i].estado)
        {

        case EST_WAIT:
            if (!gpioRead(btn_tec[i].tecla))
            {
                btn_tec[i].estado = EST_DEBOUNCE;
                delayRead(&btn_tec[i].delay);
            }
            break;

        case EST_DEBOUNCE:
            if (delayRead(&btn_tec[i].delay))
            {

                if (!gpioRead(btn_tec[i].tecla))
                {
                    btn_tec[i].estado = EST_PRESS;
                    if (i == 0){
                    	flag_btn_TEC1 = TRUE;
                    	printf("tecla 1 presionada \n\r");
                    }

                }
                else
                {
                    btn_tec[i].estado = EST_WAIT;
                }
            }
            break;

        case EST_PRESS:

            if (gpioRead(btn_tec[i].tecla))
            {
                btn_tec[i].estado = EST_WAIT;
                flag_btn_TEC1 = FALSE;

            }
            break;
        }
    }
}
