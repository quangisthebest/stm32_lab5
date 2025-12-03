#include "uart_comm_fsm.h"
#include "command_parser.h"
#include <stdio.h>
#include <string.h>

extern UART_HandleTypeDef huart2;
extern ADC_HandleTypeDef hadc1;

#define LED_ON()   HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET)
#define LED_OFF()  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET)
#define LED_TOGGLE() HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5)

static uint32_t timer = 0;
static uint32_t led_timer = 0;
static uint8_t uart_state = 0;

char txBuffer[50];

void send_ADC_data(void)
{
    uint32_t adc = HAL_ADC_GetValue(&hadc1);
    sprintf(txBuffer, "!ADC=%ld#\n", adc);
    HAL_UART_Transmit(&huart2, (uint8_t*)txBuffer, strlen(txBuffer), 100);
}

void uart_communiation_fsm(void)
{
    switch(uart_state)
    {
        case 0:   // IDLE
            LED_OFF();
            if(command_flag == CMD_RST)
            {
                command_flag = CMD_NONE;
                uart_state = 1;
            }
            break;

        case 1:   // SEND_ADC
            LED_ON();
            send_ADC_data();
            timer = HAL_GetTick();
            uart_state = 2;
            break;

        case 2:   // WAIT_OK
            if(HAL_GetTick() - led_timer > 500)
            {
                LED_TOGGLE();
                led_timer = HAL_GetTick();
            }

            if(command_flag == CMD_OK)
            {
                LED_OFF();
                command_flag = CMD_NONE;
                uart_state = 0;
            }
            else if(HAL_GetTick() - timer > 3000)
            {
                uart_state = 1;  // resend
            }
            break;
    }
}
