#include "command_parser.h"
#include <string.h>

extern uint8_t buffer[MAX_BUFFER_SIZE];
extern uint8_t index_buffer;

volatile uint8_t buffer_flag = 0;
volatile command_t command_flag = CMD_NONE;

void command_parser_fsm(void)
{
    static uint8_t state = 0;
    char c = buffer[index_buffer - 1];

    switch(state)
    {
        case 0:
            if(c == '!')
                state = 1;
            break;

        case 1:
            if(c == '#')
            {
                if(strstr((char*)buffer, "RST"))
                    command_flag = CMD_RST;

                else if(strstr((char*)buffer, "OK"))
                    command_flag = CMD_OK;

                memset(buffer, 0, MAX_BUFFER_SIZE);
                index_buffer = 0;
                buffer_flag = 0;
                state = 0;
            }
            break;
    }
}
