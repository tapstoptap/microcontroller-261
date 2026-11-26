/*
 * timer.h - TIM2 hardware-timer setup and non-blocking software timers.
 */

#ifndef INC_TIMER_H_
#define INC_TIMER_H_

#include "main.h"

#ifndef TIMER_CYCLE
#define TIMER_CYCLE     10      /* TIM2 interrupt period in ms (1 .. 6553) */
#endif

enum {
    TIMER_UART_TIMEOUT = 0,     /* 3000 ms ARQ retransmission timeout */
    TIMER_LED_BLINK,            /* 500 ms status LED toggle on PA5    */
    NO_OF_TIMERS
};

void timer_init(void);                      /* configure and start TIM2 (IT) */
void setTimer(int index, int duration_ms);  /* (re)start a software timer    */
int  isTimerExpired(int index);             /* 1 once duration has elapsed   */
void timer_run(void);                       /* advance timers every tick     */

#endif /* INC_TIMER_H_ */
