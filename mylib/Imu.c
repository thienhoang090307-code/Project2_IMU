#include "Imu.h"
volatile IMU myimu;
void Process_Imu(uint8_t data[])
{

		 uint8_t check_sum = 0;
    for(uint8_t k=0; k<10; k++)
    {
        check_sum += data[k];
    }
    if(check_sum == data[10])
    {
        myimu.Raw_Roll  = (int16_t)((data[3]<<8) | data[2]);
        myimu.Raw_Pitch = (int16_t)((data[5]<<8) | data[4]);
        myimu.Raw_Yaw   = (int16_t)((data[7]<<8) | data[6]);
        
        myimu.Roll  = myimu.Raw_Roll  / 32768.0f * 180.0f;
        myimu.Pitch = myimu.Raw_Pitch / 32768.0f * 180.0f;
        myimu.Yaw   = myimu.Raw_Yaw   / 32768.0f * 180.0f;
    }
}

uint8_t unlock[] = {0xFF, 0xAA, 0x69, 0x88, 0xB5};
uint8_t set_zero[] = {0xFF, 0xAA, 0x01, 0x04, 0x00}; 
uint8_t save[] = {0xFF, 0xAA, 0x00, 0x00, 0x00};
uint8_t start_set_zero =0;
void Start_Transmit(void)
{
	if(start_set_zero==0)
	{
		start_set_zero=1;
	}
}
void Set_zero(UART_HandleTypeDef *huart)
{

	static uint32_t time_set;
	switch(start_set_zero)
	{
		case 1:
		{
				HAL_UART_Transmit(huart , unlock, 5, 100);
				start_set_zero =2;
			break;
		}
		case 2:
		{
			if(HAL_GetTick()-time_set >= 100)
			{
				 HAL_UART_Transmit(huart , set_zero, 5, 100);
				time_set = HAL_GetTick();
				start_set_zero =3;
			}
			break;
		}	
		case 3:
			{
			if(HAL_GetTick()-time_set >= 100)
			{HAL_UART_Transmit(huart , save, 5, 100);
				time_set = HAL_GetTick();
				start_set_zero =0;
			}
			break;
		}	 
	}
}


