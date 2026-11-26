/*
 * uart_communication.c
 *
 * Implements the Stop-and-Wait ARQ protocol:
 *   - On !RST# in COMM_IDLE: sample ADC1, cache the reading, send !ADC=<val>#.
 *   - In COMM_WAIT_OK: wait up to UART_TIMEOUT_MS (3 s) for !OK#.
 *   - On timeout: retransmit the cached reading and restart the 3 s timer.
 */

#include "uart_communication.h"
#include "global.h"
#include "timer.h"
#include <stdio.h>

extern ADC_HandleTypeDef  hadc1;
extern UART_HandleTypeDef huart2;

typedef enum {
    COMM_IDLE = 0,
    COMM_SEND_ADC,
    COMM_WAIT_OK
} CommState;

static CommState comm_state       = COMM_IDLE;
static uint32_t  cached_adc_value = 0;

void uart_communication_init(void)
{
    comm_state       = COMM_IDLE;
    cached_adc_value = 0;
}

static uint32_t read_adc_sample(void)
{
    HAL_ADC_PollForConversion(&hadc1, 10);
    return HAL_ADC_GetValue(&hadc1);
}

static void send_adc_packet(void)
{
    char tx_buf[32];
    int len = snprintf(tx_buf, sizeof(tx_buf), "\r\n!ADC=%lu#\r\n",
                       (unsigned long)cached_adc_value);
    if (len > 0 && len < (int)sizeof(tx_buf)) {
        HAL_UART_Transmit(&huart2, (uint8_t *)tx_buf, (uint16_t)len, 1000);
    }
}

void uart_communication_fsm(void)
{
    switch (comm_state) {
    case COMM_IDLE:
        if (command_flag == 1) {
            command_flag = 0;
            if (command_data == CMD_RST) {
                cached_adc_value = read_adc_sample();
                comm_state = COMM_SEND_ADC;
            }
        }
        break;

    case COMM_WAIT_OK:
        if (command_flag == 1) {
            command_flag = 0;
            if (command_data == CMD_OK) {
                comm_state = COMM_IDLE;
            }
        } else if (isTimerExpired(TIMER_UART_TIMEOUT)) {
            comm_state = COMM_SEND_ADC;
        }
        break;

    case COMM_SEND_ADC:
        break;

    default:
        comm_state = COMM_IDLE;
        break;
    }

    if (comm_state == COMM_SEND_ADC) {
        send_adc_packet();
        setTimer(TIMER_UART_TIMEOUT, UART_TIMEOUT_MS);
        comm_state = COMM_WAIT_OK;
    }
}
