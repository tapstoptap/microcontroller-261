/*
 * timer.c
 *
 * Configures TIM2 for a periodic TIMER_CYCLE ms interrupt and manages
 * non-blocking software timers used by the UART ARQ timeout and status LED.
 */

#include "timer.h"

extern TIM_HandleTypeDef htim2;

#if (TIMER_CYCLE < 1) || (TIMER_CYCLE > 6553)
#error "TIMER_CYCLE must be between 1 and 6553 ms"
#endif

#define TIM_TICK_HZ     10000U      /* counter clock after prescaler (0.1 ms) */

static volatile int     timer_counter[NO_OF_TIMERS];
static volatile uint8_t timer_flag[NO_OF_TIMERS];

void timer_init(void)
{
    uint32_t tim_clk = HAL_RCC_GetPCLK1Freq();
    if ((RCC->CFGR & RCC_CFGR_PPRE1) != RCC_CFGR_PPRE1_DIV1) {
        tim_clk *= 2U;
    }

    uint32_t psc = (tim_clk / TIM_TICK_HZ) - 1U;
    uint32_t arr = ((uint32_t)TIMER_CYCLE * (TIM_TICK_HZ / 1000U)) - 1U;

    htim2.Init.Prescaler = psc;
    htim2.Init.Period    = arr;
    htim2.Instance->PSC  = psc;
    htim2.Instance->ARR  = arr;
    htim2.Instance->EGR  = TIM_EGR_UG;
    __HAL_TIM_CLEAR_FLAG(&htim2, TIM_FLAG_UPDATE);

    HAL_TIM_Base_Start_IT(&htim2);
}

void setTimer(int index, int duration_ms)
{
    if (index < 0 || index >= NO_OF_TIMERS) return;

    int ticks = (duration_ms + TIMER_CYCLE / 2) / TIMER_CYCLE;
    if (ticks < 1) ticks = 1;

    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    timer_counter[index] = ticks;
    timer_flag[index]    = 0;
    __set_PRIMASK(primask);
}

int isTimerExpired(int index)
{
    if (index < 0 || index >= NO_OF_TIMERS) return 0;
    return timer_flag[index];
}

void timer_run(void)
{
    for (int i = 0; i < NO_OF_TIMERS; i++) {
        if (timer_counter[i] > 0) {
            timer_counter[i]--;
            if (timer_counter[i] == 0) {
                timer_flag[i] = 1;
            }
        }
    }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM2) {
        timer_run();
    }
}
