/*
 * global.h
 *
 * Shared configuration constants, command codes, and inter-module state
 * for Lab 5 (UART + ADC Flow and Error Control).
 *
 * Pin map (STM32F103C6Ux):
 *   PA0 (ADC1_IN0)  : Analog sensor input (voltage follower output)
 *   PA2 (USART2_TX) : UART transmit (9600-8N1) -> Virtual Terminal RXD
 *   PA3 (USART2_RX) : UART receive  (9600-8N1) <- Virtual Terminal TXD
 *   PA5 (LED_RED)   : Status LED (500 ms non-blocking blink)
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "main.h"
#include <stdint.h>

#ifndef LED_RED_Pin
#define LED_RED_Pin         GPIO_PIN_5
#endif

#ifndef LED_RED_GPIO_Port
#define LED_RED_GPIO_Port   GPIOA
#endif

#define MAX_BUFFER_SIZE     30U
#define UART_TIMEOUT_MS     3000
#define LED_BLINK_PERIOD_MS 500

typedef enum {
    CMD_NONE = 0,
    CMD_RST,
    CMD_OK
} CommandCode;

extern uint8_t          temp;
extern uint8_t          buffer[MAX_BUFFER_SIZE];
extern volatile uint8_t index_buffer;
extern volatile uint8_t buffer_flag;

extern uint8_t          command_flag;
extern CommandCode      command_data;

#endif /* INC_GLOBAL_H_ */
