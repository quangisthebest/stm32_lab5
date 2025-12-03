#ifndef __COMMAND_PARSER_H
#define __COMMAND_PARSER_H

#include "main.h"

#define MAX_BUFFER_SIZE 30

typedef enum {
    CMD_NONE = 0,
    CMD_RST,
    CMD_OK
} command_t;

extern volatile uint8_t buffer_flag;
extern volatile command_t command_flag;

void command_parser_fsm(void);

#endif
