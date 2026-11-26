/*
 * command_parser.c
 *
 * Extracts !RST# and !OK# command frames from the UART RX ring buffer using a
 * character-by-character finite state machine.
 */

#include "command_parser.h"
#include "global.h"

typedef enum {
    PARSER_WAIT_START = 0,
    PARSER_START,
    PARSER_R,
    PARSER_RS,
    PARSER_RST,
    PARSER_O,
    PARSER_OK
} ParserState;

uint8_t          temp = 0;
uint8_t          buffer[MAX_BUFFER_SIZE];
volatile uint8_t index_buffer = 0;
volatile uint8_t buffer_flag  = 0;

uint8_t          command_flag = 0;
CommandCode      command_data = CMD_NONE;

static uint8_t     read_index   = 0;
static ParserState parser_state = PARSER_WAIT_START;

void command_parser_init(void)
{
    index_buffer = 0;
    read_index   = 0;
    buffer_flag  = 0;
    command_flag = 0;
    command_data = CMD_NONE;
    parser_state = PARSER_WAIT_START;
}

void command_parser_rx_byte(uint8_t byte)
{
    buffer[index_buffer] = byte;
    index_buffer++;
    if (index_buffer >= MAX_BUFFER_SIZE) {
        index_buffer = 0;
    }
    buffer_flag = 1;
}

static void parser_step(uint8_t c)
{
    /* Any '!' restarts frame matching so prefixes like "!!RST#" or "!RS!RST#" recover cleanly. */
    if (c == '!') {
        parser_state = PARSER_START;
        return;
    }

    switch (parser_state) {
    case PARSER_WAIT_START:
        break;

    case PARSER_START:
        if (c == 'R') {
            parser_state = PARSER_R;
        } else if (c == 'O') {
            parser_state = PARSER_O;
        } else {
            parser_state = PARSER_WAIT_START;
        }
        break;

    case PARSER_R:
        parser_state = (c == 'S') ? PARSER_RS : PARSER_WAIT_START;
        break;

    case PARSER_RS:
        parser_state = (c == 'T') ? PARSER_RST : PARSER_WAIT_START;
        break;

    case PARSER_RST:
        if (c == '#') {
            command_data = CMD_RST;
            command_flag = 1;
        }
        parser_state = PARSER_WAIT_START;
        break;

    case PARSER_O:
        parser_state = (c == 'K') ? PARSER_OK : PARSER_WAIT_START;
        break;

    case PARSER_OK:
        if (c == '#') {
            command_data = CMD_OK;
            command_flag = 1;
        }
        parser_state = PARSER_WAIT_START;
        break;

    default:
        parser_state = PARSER_WAIT_START;
        break;
    }
}

void command_parser_fsm(void)
{
    while (read_index != index_buffer && command_flag == 0) {
        uint8_t c = buffer[read_index];
        read_index++;
        if (read_index >= MAX_BUFFER_SIZE) {
            read_index = 0;
        }
        parser_step(c);
    }

    /* Keep buffer_flag armed if unread bytes remain after emitting a command. */
    if (read_index != index_buffer) {
        buffer_flag = 1;
    }
}
