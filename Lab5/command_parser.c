#include "command_parser.h"
#include <string.h>

#define MAX_CMD_LEN 10

typedef enum {
    WAIT_START,
    READ_CMD
} ParserState;

uint8_t temp = 0;
uint8_t buffer[MAX_BUFFER_SIZE];
uint8_t index_buffer = 0;
uint8_t buffer_flag = 0;

uint8_t command_flag = 0;
uint8_t command_data = CMD_NONE;

static ParserState parser_state = WAIT_START;
static uint8_t index_read = 0;
static char cmd_str[MAX_CMD_LEN];
static uint8_t cmd_idx = 0;

void command_parser_fsm(void) {
    while (index_read != index_buffer) {
        uint8_t ch = buffer[index_read++];
        if (index_read == MAX_BUFFER_SIZE) {
            index_read = 0;
        }

        switch (parser_state) {
            case WAIT_START:
                if (ch == '!') {
                    cmd_idx = 0;
                    memset(cmd_str, 0, sizeof(cmd_str));
                    parser_state = READ_CMD;
                }
                break;

            case READ_CMD:
                if (ch == '!') {
                    cmd_idx = 0;
                    memset(cmd_str, 0, sizeof(cmd_str));
                } else if (ch == '#') {
                    cmd_str[cmd_idx] = '\0';
                    if (strcmp(cmd_str, "RST") == 0) {
                        command_data = CMD_RST;
                        command_flag = 1;
                    } else if (strcmp(cmd_str, "OK") == 0) {
                        command_data = CMD_OK;
                        command_flag = 1;
                    }
                    parser_state = WAIT_START;
                } else {
                    if (cmd_idx < MAX_CMD_LEN - 1) {
                        cmd_str[cmd_idx++] = (char)ch;
                    } else {
                        parser_state = WAIT_START;
                    }
                }
                break;

            default:
                parser_state = WAIT_START;
                break;
        }
    }
}
