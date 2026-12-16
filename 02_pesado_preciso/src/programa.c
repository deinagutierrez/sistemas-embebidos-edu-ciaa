#include "sapi.h"
#include "board.h"
#include "button.h"
#include "chip.h"
//#include "led.h"

// constante para el timer0
#define TIMER_FREC 204000000  // 204 MHz
#define MATCH_TIME_SEC 5
#define MATCH_VALUE (TIMER_FREC * MATCH_TIME_SEC)

typedef enum {
    EST_ESPERA,
    EST_PESADO,
    EST_VACIADO,
    EST_ERROR,
    EST_APAGADO
} estado_maquina_t;

static estado_maquina_t est_act_maq;

bool_t compuerta_1, compuerta_2, basculante;

/* Flags para comunicación */
bool_t flag_btn_TEC1 = FALSE;
bool_t flag_btn_TEC2 = FALSE;
bool_t flag_btn_TEC3 = FALSE;
bool_t flag_btn_TEC4 = FALSE;
bool_t timerInterruptFlag = FALSE;

/* Prototipos */
void inicioMaquina(void);
void initTimer0(void);

int main(void)
{
    boardConfig();
    initTimer0();
    inicioMaquina();

    InitMefButton();
   // InitMefLed();

    while (1)
    {
        ActualizarMefButton();
        //ActualizarMefLed();

        //control superior
        if (flag_btn_TEC1 && est_act_maq != EST_APAGADO)
        {
            est_act_maq = EST_APAGADO;
            flag_btn_TEC1 = FALSE;
        } else if ( est_act_maq != EST_APAGADO && flag_btn_TEC2)
        {
            est_act_maq = EST_ERROR;
            flag_btn_TEC2 = FALSE;
            flag_btn_TEC3 = FALSE;
            Chip_TIMER_Reset(LPC_TIMER0); // RESET de timer forzado
        }

        switch (est_act_maq)
        {
            case EST_ESPERA:
                gpioWrite(LEDB, ON);
                gpioWrite(LED1, ON);

                if (compuerta_1 && flag_btn_TEC4 ) {
                    flag_btn_TEC4 = FALSE;
                    compuerta_1 = FALSE;
                    timerInterruptFlag = FALSE;
                    Chip_TIMER_Reset(LPC_TIMER0); // RESET de timer forzado

                } else if (!compuerta_1 && (compuerta_2 && flag_btn_TEC4))
                {
                    compuerta_2 = FALSE;
                    gpioWrite(LED1, OFF);
                    timerInterruptFlag = FALSE;
                    est_act_maq = EST_PESADO;
                    Chip_TIMER_Reset(LPC_TIMER0);
                }

                if (timerInterruptFlag) {
                    est_act_maq = EST_ERROR;
                    Chip_TIMER_Reset(LPC_TIMER0);
                }
                break;

            case EST_PESADO:
                gpioWrite(LED2, ON);


                if (timerInterruptFlag) {
                	timerInterruptFlag = FALSE;
                	gpioWrite(LED2, OFF);
                	est_act_maq = EST_VACIADO;

                    Chip_TIMER_Reset(LPC_TIMER0);
                }
                break;

            case EST_VACIADO:
                gpioWrite(LED3, ON);
                basculante = TRUE;


                if (timerInterruptFlag) {
                    timerInterruptFlag = FALSE;
                    compuerta_1 = TRUE;
                    compuerta_2 = TRUE;
                    basculante = FALSE;
                    est_act_maq = EST_ESPERA;
                    gpioWrite(LED3, OFF);
                    gpioWrite(LEDB, OFF);


                    resetFalgsTec();

                    Chip_TIMER_Reset(LPC_TIMER0);
                }

                break;

            case EST_ERROR:
                gpioWrite(LEDR, ON);
                gpioWrite(LEDB, OFF);
                gpioWrite(LED3, OFF);
			    gpioWrite(LED2, OFF);
			    gpioWrite(LED1, OFF);

			    compuerta_1 = FALSE;
			        compuerta_2 = FALSE;
			        basculante = FALSE;

                if (flag_btn_TEC3) {
                    est_act_maq = EST_VACIADO;
                    flag_btn_TEC3 = FALSE;
                    gpioWrite(LEDR, OFF);
                    gpioWrite(LEDB, ON);
                }
                break;

            case EST_APAGADO:
                gpioWrite(LEDR, OFF);
                gpioWrite(LEDG, ON);
                gpioWrite(LEDB, OFF);
                gpioWrite(LED2, OFF);
                gpioWrite(LED3, OFF);
                gpioWrite(LED1, OFF);
                if (flag_btn_TEC1) { // salida de estado apagado
                    flag_btn_TEC1 = FALSE;
                    est_act_maq = EST_VACIADO;
                    gpioWrite(LEDG, OFF);
                    timerInterruptFlag = FALSE;
                    Chip_TIMER_Reset(LPC_TIMER0);
                }
                break;
        }
    }

    return 0;
}

void initTimer0(void) {
    Chip_TIMER_Init(LPC_TIMER0);
    Chip_TIMER_Reset(LPC_TIMER0);
    Chip_TIMER_MatchEnableInt(LPC_TIMER0, 0);
    Chip_TIMER_SetMatch(LPC_TIMER0, 0, MATCH_VALUE);
    Chip_TIMER_ResetOnMatchEnable(LPC_TIMER0, 0);
    NVIC_EnableIRQ(TIMER0_IRQn);
    Chip_TIMER_Enable(LPC_TIMER0);
}

void TIMER0_IRQHandler(void) {
    if (Chip_TIMER_MatchPending(LPC_TIMER0, 0)) {
        Chip_TIMER_ClearMatch(LPC_TIMER0, 0);
        timerInterruptFlag = TRUE;
    }
}

void resetFalgsTec(void){
	flag_btn_TEC1 = FALSE;
	flag_btn_TEC2 = FALSE;
	flag_btn_TEC3 = FALSE;
	flag_btn_TEC4 = FALSE;
}

void inicioMaquina(void)
{
    gpioInit(LEDR, GPIO_OUTPUT);
    gpioInit(LEDB, GPIO_OUTPUT);
    gpioInit(LED2, GPIO_OUTPUT);
    gpioInit(LED3, GPIO_OUTPUT);

    InitMefButton();

    est_act_maq = EST_ESPERA;
    compuerta_1 = TRUE;
    compuerta_2 = TRUE;
    basculante = FALSE;
}
