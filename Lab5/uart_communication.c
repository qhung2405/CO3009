#include "uart_communication.h"

typedef enum {
    STATE_IDLE,
    STATE_WAIT_OK
} CommState;

static CommState comm_state = STATE_IDLE;
static uint32_t adc_value = 0;
static uint32_t last_sent_time = 0;
static char tx_buffer[30];

void uart_communiation_fsm(void) {
    switch (comm_state) {
        case STATE_IDLE:
            if (command_flag == 1) {
                command_flag = 0;
                if (command_data == CMD_RST) {
                    // Đọc giá trị ADC mới và gửi gói tin lần đầu
                    adc_value = HAL_ADC_GetValue(&hadc1);
                    int len = sprintf(tx_buffer, "\r\n!ADC=%lu#\r\n", adc_value);
                    HAL_UART_Transmit(&huart2, (uint8_t *)tx_buffer, len, 100);

                    last_sent_time = HAL_GetTick();
                    comm_state = STATE_WAIT_OK;
                }
            }
            break;

        case STATE_WAIT_OK:
            if (command_flag == 1) {
                command_flag = 0;
                if (command_data == CMD_OK) {
                    comm_state = STATE_IDLE;
                } else if (command_data == CMD_RST) {
                    adc_value = HAL_ADC_GetValue(&hadc1);
                    int len = sprintf(tx_buffer, "\r\n!ADC=%lu#\r\n", adc_value);
                    HAL_UART_Transmit(&huart2, (uint8_t *)tx_buffer, len, 100);
                    last_sent_time = HAL_GetTick();
                }
            } else if (HAL_GetTick() - last_sent_time >= 3000) {
                int len = sprintf(tx_buffer, "\r\n!ADC=%lu#\r\n", adc_value);
                HAL_UART_Transmit(&huart2, (uint8_t *)tx_buffer, len, 100);

                last_sent_time = HAL_GetTick();
            }
            break;

        default:
            comm_state = STATE_IDLE;
            break;
    }
}
