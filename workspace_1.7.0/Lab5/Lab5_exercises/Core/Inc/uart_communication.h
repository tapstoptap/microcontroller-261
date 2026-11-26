/*
 * uart_communication.h - Stop-and-Wait ARQ communication FSM over USART2.
 */

#ifndef INC_UART_COMMUNICATION_H_
#define INC_UART_COMMUNICATION_H_

void uart_communication_init(void);
void uart_communication_fsm(void);

#endif /* INC_UART_COMMUNICATION_H_ */
