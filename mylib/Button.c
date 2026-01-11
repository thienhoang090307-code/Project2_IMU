#include "Button.h"

__weak void butt_pressing_callback()
{

}

__weak void butt_release_callback()
{

}

__weak void butt_short_pressing_callback()
{

}

__weak void butt_hold_pressing_callback()
{

}

void butt_handle(Button_Typedef* ButtonX)
{
	//-----loc nhieu-----
	uint8_t sta = HAL_GPIO_ReadPin(ButtonX->GPIOx, ButtonX->GPIO_Pin);
	if (sta != ButtonX->butt_filter)
	{
		ButtonX->butt_filter = sta;
		ButtonX->is_debouncing = 1;
		ButtonX->time_debounce = HAL_GetTick();
	}
	//-----xac lap-------
	if (ButtonX->is_debouncing && (HAL_GetTick() - ButtonX->time_debounce >= 15))
	{
		ButtonX->butt_curr = ButtonX->butt_filter;
		ButtonX->is_debouncing = 0;
	}
	//------xu li--------
	if (ButtonX->butt_curr != ButtonX->butt_last)
	{
		if (ButtonX->butt_curr == 1)
		{
			ButtonX->is_holding = 1;
			butt_pressing_callback();
			ButtonX->time_startPress = HAL_GetTick();
		}
		else
		{
			if (HAL_GetTick() - ButtonX->time_startPress <= 500) 
			{
				butt_short_pressing_callback();
			}
			butt_release_callback();
			ButtonX->is_holding = 0;
		}
		
		ButtonX->butt_last = ButtonX->butt_curr;
	}
	if (ButtonX->is_holding && HAL_GetTick() - ButtonX->time_startPress >= 1000)
	{
		butt_hold_pressing_callback();
		ButtonX->is_holding = 0;
	}
}

void button_init(Button_Typedef *ButtonX, GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
	ButtonX->butt_curr = 0;
	ButtonX->butt_last = 0;
	ButtonX->butt_filter = 0;
	ButtonX->is_holding = 0;
	ButtonX->GPIOx = GPIOx;
	ButtonX->GPIO_Pin = GPIO_Pin;
}
