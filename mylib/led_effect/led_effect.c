#include "led_effect.h"

extern TIM_HandleTypeDef htim1;

	
	
led_mode currentMode;
uint8_t led_state = 0;       //trang thai bat tat
uint32_t led_timestamp = 0; // dem thoi gian
uint32_t led_delay=500;			// do chung 500ms
int cur_duty = 0;           // do sang 0-100
int step = 1;               // buoc nhay
uint32_t pwm_timestamp = 0;



void pwm_duty(TIM_HandleTypeDef *htim, uint32_t Channel, uint8_t Duty)
{
			if (Duty > 100) Duty = 100; // KHONG VUOT QUA 100%
			
			uint32_t period = __HAL_TIM_GET_AUTORELOAD(htim); // LAY DO DAI COUNTER PERIOD DUOC CAU HINH TRONNG CUBEMX

			uint32_t pulse = (Duty * (period + 1)) / 100;  // TINH DO RONG XUNG

			__HAL_TIM_SET_COMPARE(htim, Channel, pulse);	// NAP DO RONG XUNG VAO
			
}		

	
//-----------HIEU UNG SANG DAN/TOI DAN-----------
void led_breathing_effect()
{
		if (HAL_GetTick() - pwm_timestamp >= 10) // 10MS CAP NHAT DO SANG 1 LAN
			{
					pwm_timestamp = HAL_GetTick(); // MOC THOI GIAN
	
					pwm_duty(&htim1, TIM_CHANNEL_1, cur_duty); // CAP NHAT DO SANG

					cur_duty += step; // TANG BUOC SANG
					
					//----DAO CHIEU-------
					if (cur_duty >= 100)
						{
							cur_duty = 100; 
							step = -1;      
						}
					else if (cur_duty <= 0) 
						{
							cur_duty = 0;   
							step = 1;       
						}
			}
}

void led_handle() 
{
		switch (currentMode)
			{
				case LED_OFF:               // DEN TAT CHO DUTY = 0%
					pwm_duty(&htim1, TIM_CHANNEL_1,0);
					
				break;
			
				case LED_ON:								// DEN SANG CHO DUTY = 100%
					pwm_duty(&htim1, TIM_CHANNEL_1,100);
				break;
				
				case LED_BLINK:							// DEN NHAY 500MS NEU DUNG LÀ DEN SANG THI 100%, SAI THI 0%
		if(HAL_GetTick() - led_timestamp >= led_delay)
      {
				led_timestamp = HAL_GetTick();
				led_state = !led_state;
				pwm_duty(&htim1, TIM_CHANNEL_1, led_state ? 100 : 0); 
      }	
				break;
				
				case LED_GRAD:							
				led_breathing_effect();
				break;
			default:
     break;	
			}
	}
