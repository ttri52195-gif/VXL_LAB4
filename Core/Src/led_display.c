#include "main.h"
#include "led_display.h"

 uint16_t Led_Mode_Pin[4] = {
		LED_MODE_A_Pin,
		LED_MODE_B_Pin,
		LED_MODE_C_Pin,
		LED_MODE_D_Pin
};

 uint16_t Led_WE_0[4] = {
		WE_LED_A_Pin,
		WE_LED_B_Pin,
		WE_LED_C_Pin,
		WE_LED_D_Pin
};
 uint16_t Led_WE_1[4] = {
		WE_LED_A1_Pin,
		WE_LED_B1_Pin,
		WE_LED_C1_Pin,
		WE_LED_D1_Pin
};

 uint16_t Led_NS_0[4] = {
		NS_LED_A_Pin,
		NS_LED_B_Pin,
		NS_LED_C_Pin,
		NS_LED_D_Pin,
};

 uint16_t Led_NS_1[4] = {
		NS_LED_A1_Pin,
		NS_LED_B1_Pin,
		NS_LED_C1_Pin,
		NS_LED_D1_Pin
};

 void Control_NS(GPIO_PinState  RED_STATE, GPIO_PinState  YELLOW_STATE, GPIO_PinState  GREEN_STATE)
 {
 	 HAL_GPIO_WritePin(GPIOB, NS_RED_Pin, RED_STATE);
 	 HAL_GPIO_WritePin(GPIOB, NS_YELLOW_Pin, YELLOW_STATE);
 	 HAL_GPIO_WritePin(GPIOB, NS_GREEN_Pin, GREEN_STATE);
 }
 void Control_EW(GPIO_PinState  RED_STATE, GPIO_PinState  YELLOW_STATE, GPIO_PinState  GREEN_STATE)
 {
 	 HAL_GPIO_WritePin(GPIOB, WE_RED_Pin, RED_STATE);
 	 HAL_GPIO_WritePin(GPIOB, WE_YELLOW_Pin, YELLOW_STATE);
 	 HAL_GPIO_WritePin(GPIOB, WE_GREEN_Pin, GREEN_STATE);
 }

void display_LED_Mode(uint8_t num)
{
   for(uint8_t i = 0; i < 4; ++i)
   {
	   if((num>>i)&1)
		   HAL_GPIO_WritePin(GPIOA, Led_Mode_Pin[i], SET);
	   else
		   HAL_GPIO_WritePin(GPIOA, Led_Mode_Pin[i], RESET);
   }

}

void display_LED_WE(uint8_t num)
{

	  uint8_t first_digit  = num/10;
	  uint8_t second_digit = num-first_digit*10;

  for(uint8_t i = 0; i < 4; ++i)
    {
 	   if((first_digit>>i)&1)
 		   HAL_GPIO_WritePin(GPIOA, Led_WE_0[i], SET);
 	   else
 		   HAL_GPIO_WritePin(GPIOA, Led_WE_0[i], RESET);

 	    if((second_digit>>i)&1)
 	  		   HAL_GPIO_WritePin(GPIOA, Led_WE_1[i], SET);
 	  	   else
 	  		   HAL_GPIO_WritePin(GPIOA, Led_WE_1[i], RESET);
    }

}

void display_LED_NS(uint8_t num)
{
	      uint8_t first_digit  = num/10;
		  uint8_t second_digit = num-first_digit*10;
	  for(uint8_t i = 0; i < 4; ++i)
	    {
	 	   if((first_digit>>i)&1)
	 		   HAL_GPIO_WritePin(GPIOA, Led_NS_0[i], SET);
	 	   else
	 		   HAL_GPIO_WritePin(GPIOA, Led_NS_0[i], RESET);

	 	   if((second_digit>>i)&1)
	 	 	  HAL_GPIO_WritePin(GPIOB, Led_NS_1[i], SET);
	 	 	  else
	 	 	  HAL_GPIO_WritePin(GPIOB, Led_NS_1[i], RESET);
	    }


}
