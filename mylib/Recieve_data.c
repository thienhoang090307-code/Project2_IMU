#include "Recieve_data.h"
#include "Imu.h"

uint8_t rx_buffer[11];
uint8_t rx_indx = 0; 
uint8_t data_rx;
void Recieve_Data(UART_HandleTypeDef *huart)
{
		if(huart->Instance == USART1)
    {
			if(rx_indx == 0)
        {
            if(data_rx == 0x55)
            {
                rx_buffer[rx_indx] = data_rx;
                rx_indx++;
            }
        }
        
        else if(rx_indx == 1)
        {
            if(data_rx == 0x53)
            {
                rx_buffer[rx_indx] = data_rx;
                rx_indx++;
            }
            else 
            {
                rx_indx = 0; 
            }
        }
        
        else
        {
            rx_buffer[rx_indx] = data_rx;
            rx_indx++;
            
            
            if(rx_indx >= 11)
            {
                Process_Imu(rx_buffer);
                HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13); 
                rx_indx = 0; 
            }
        }
        
        HAL_UART_Receive_IT( huart, &data_rx, 1);
    }
	}
