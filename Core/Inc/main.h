/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"
#include "led_display.h"
#include "input_reading.h"
#include "input_processing.h"
#include "timer.h"
#include "Scheduler.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define LED_MODE_A_Pin GPIO_PIN_0
#define LED_MODE_A_GPIO_Port GPIOA
#define LED_MODE_B_Pin GPIO_PIN_1
#define LED_MODE_B_GPIO_Port GPIOA
#define LED_MODE_C_Pin GPIO_PIN_2
#define LED_MODE_C_GPIO_Port GPIOA
#define LED_MODE_D_Pin GPIO_PIN_3
#define LED_MODE_D_GPIO_Port GPIOA
#define WE_LED_A_Pin GPIO_PIN_4
#define WE_LED_A_GPIO_Port GPIOA
#define WE_LED_B_Pin GPIO_PIN_5
#define WE_LED_B_GPIO_Port GPIOA
#define WE_LED_C_Pin GPIO_PIN_6
#define WE_LED_C_GPIO_Port GPIOA
#define WE_LED_D_Pin GPIO_PIN_7
#define WE_LED_D_GPIO_Port GPIOA
#define Button_Select_Pin GPIO_PIN_0
#define Button_Select_GPIO_Port GPIOB
#define Button_Increase_Pin GPIO_PIN_1
#define Button_Increase_GPIO_Port GPIOB
#define Button_Summit_Pin GPIO_PIN_2
#define Button_Summit_GPIO_Port GPIOB
#define WE_RED_Pin GPIO_PIN_10
#define WE_RED_GPIO_Port GPIOB
#define WE_YELLOW_Pin GPIO_PIN_11
#define WE_YELLOW_GPIO_Port GPIOB
#define WE_GREEN_Pin GPIO_PIN_12
#define WE_GREEN_GPIO_Port GPIOB
#define WE_LED_A1_Pin GPIO_PIN_8
#define WE_LED_A1_GPIO_Port GPIOA
#define WE_LED_B1_Pin GPIO_PIN_9
#define WE_LED_B1_GPIO_Port GPIOA
#define WE_LED_C1_Pin GPIO_PIN_10
#define WE_LED_C1_GPIO_Port GPIOA
#define WE_LED_D1_Pin GPIO_PIN_11
#define WE_LED_D1_GPIO_Port GPIOA
#define NS_LED_A_Pin GPIO_PIN_12
#define NS_LED_A_GPIO_Port GPIOA
#define NS_LED_B_Pin GPIO_PIN_13
#define NS_LED_B_GPIO_Port GPIOA
#define NS_LED_C_Pin GPIO_PIN_14
#define NS_LED_C_GPIO_Port GPIOA
#define NS_LED_D_Pin GPIO_PIN_15
#define NS_LED_D_GPIO_Port GPIOA
#define NS_LED_A1_Pin GPIO_PIN_3
#define NS_LED_A1_GPIO_Port GPIOB
#define NS_LED_B1_Pin GPIO_PIN_4
#define NS_LED_B1_GPIO_Port GPIOB
#define NS_LED_C1_Pin GPIO_PIN_5
#define NS_LED_C1_GPIO_Port GPIOB
#define NS_LED_D1_Pin GPIO_PIN_6
#define NS_LED_D1_GPIO_Port GPIOB
#define NS_RED_Pin GPIO_PIN_7
#define NS_RED_GPIO_Port GPIOB
#define NS_YELLOW_Pin GPIO_PIN_8
#define NS_YELLOW_GPIO_Port GPIOB
#define NS_GREEN_Pin GPIO_PIN_9
#define NS_GREEN_GPIO_Port GPIOB
/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
