#include "board.h"
#include "app.h"

/*******************************************************************************
 * Timing Morse (în ms)
 ******************************************************************************/
#define DOT_MS    200U   // durata unui punct
#define DASH_MS   600U   // durata unei liniuțe (3x DOT)
#define SYM_GAP   200U   // pauza între simboluri (punct/liniuță)
#define LET_GAP   600U   // pauza între litere (3x DOT)
#define WORD_GAP  1400U  // pauza după cuvânt (7x DOT)

/*******************************************************************************
 * Secvența SALUT
 * pozitiv = LED aprins N ms
 * negativ = LED stins  N ms
 ******************************************************************************/
static const int32_t morse_salut[] = {
    /* S = · · · */
    DOT_MS,  -SYM_GAP,
    DOT_MS,  -SYM_GAP,
    DOT_MS,  -LET_GAP,

    /* A = · — */
    DOT_MS,  -SYM_GAP,
    DASH_MS, -LET_GAP,

    /* L = · — · · */
    DOT_MS,  -SYM_GAP,
    DASH_MS, -SYM_GAP,
    DOT_MS,  -SYM_GAP,
    DOT_MS,  -LET_GAP,

    /* U = · · — */
    DOT_MS,  -SYM_GAP,
    DOT_MS,  -SYM_GAP,
    DASH_MS, -LET_GAP,

    /* T = — */
    DASH_MS, -WORD_GAP,
};

#define MORSE_LEN (sizeof(morse_salut) / sizeof(morse_salut[0]))

/*******************************************************************************
 * Variabilă globală incrementată la fiecare 1ms de SysTick
 ******************************************************************************/
static volatile uint32_t tick_ms = 0;

/*******************************************************************************
 * Întreruperea SysTick — se apelează la fiecare 1ms
 ******************************************************************************/
void SysTick_Handler(void)
{
    tick_ms++;
}

/*******************************************************************************
 * Funcție de așteptare
 ******************************************************************************/
static void delay_ms(uint32_t ms)
{
    uint32_t start = tick_ms;
    while ((tick_ms - start) < ms)
    {
        // așteaptă activ până trec ms milisecunde
    }
}

/*******************************************************************************
 * Main
 ******************************************************************************/
int main(void)
{
    BOARD_InitHardware();

    while (1)
    {
        for (uint32_t i = 0; i < MORSE_LEN; i++)
        {
            if (morse_salut[i] > 0)
            {
                LED_RED_ON();
                delay_ms((uint32_t)morse_salut[i]);
            }
            else
            {
                LED_RED_OFF();
                delay_ms((uint32_t)(-morse_salut[i]));
            }
        }
    }
}
