/*
 * command_parser.h - Ring-buffered UART command parser FSM (!RST# and !OK#).
 */

#ifndef INC_COMMAND_PARSER_H_
#define INC_COMMAND_PARSER_H_

#include <stdint.h>

void command_parser_init(void);
void command_parser_rx_byte(uint8_t byte);
void command_parser_fsm(void);

#endif /* INC_COMMAND_PARSER_H_ */
