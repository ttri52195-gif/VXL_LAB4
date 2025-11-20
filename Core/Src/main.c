/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"


/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;

/* USER CODE BEGIN PV */
typedef enum {
    MODE_AUTO = 1,
    MODE_CONFIG_RED = 2,
    MODE_CONFIG_YELLOW = 3,
    MODE_CONFIG_GREEN = 4,
    MODE_MANUAL = 5
} TrafficMode_t;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM2_Init(void);
static void MX_TIM1_Init(void);
static void MX_TIM3_Init(void);
/* USER CODE BEGIN PFP */
/* USER CODE END PFP */
/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
uint8_t count = 0;
void set_traffic_lights(uint8_t ns_red, uint8_t ns_yellow, uint8_t ns_green,
                        uint8_t ew_red, uint8_t ew_yellow, uint8_t ew_green,
                        uint8_t display_time) {
    Control_NS(ns_red, ns_yellow, ns_green);
    Control_EW(ew_red, ew_yellow, ew_green);
    display_LED_NS(display_time);
    display_LED_WE(display_time);
}

void Config_Mode() {
    uint8_t display_time;
    uint8_t red = GPIO_PIN_RESET, yellow = GPIO_PIN_RESET, green = GPIO_PIN_RESET;

    switch(Led_Mode_value) {
        case 2:
            red = GPIO_PIN_SET;
            display_time = Red_time_actual + Increase_value;
            break;

        case 3:
            yellow = GPIO_PIN_SET;
            display_time = Yellow_time_actual + Increase_value;
            break;

        case 4:
            green = GPIO_PIN_SET;
            display_time = Green_time_actual + Increase_value;
            break;

        default:
            return;
    }

    count = 0;
    set_traffic_lights(red, yellow, green, red, yellow, green, display_time);
}

void Manual_Mode() {
    if (Led_Mode_value != 5) return;

    const struct {
        uint8_t ns_red, ns_yellow, ns_green;
        uint8_t ew_red, ew_yellow, ew_green;
        uint8_t ns_time, ew_time;
    } states[] = {

        {GPIO_PIN_SET, GPIO_PIN_RESET, GPIO_PIN_RESET,
         GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_SET,
         Red_time_actual, Green_time_actual},

        {GPIO_PIN_SET, GPIO_PIN_RESET, GPIO_PIN_RESET,
         GPIO_PIN_RESET, GPIO_PIN_SET, GPIO_PIN_RESET,
         Red_time_actual, Yellow_time_actual},

        {GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_SET,
         GPIO_PIN_SET, GPIO_PIN_RESET, GPIO_PIN_RESET,
         Green_time_actual, Red_time_actual},

        {GPIO_PIN_RESET, GPIO_PIN_SET, GPIO_PIN_RESET,
         GPIO_PIN_SET, GPIO_PIN_RESET, GPIO_PIN_RESET,
         Yellow_time_actual, Red_time_actual}
    };

    if (handle >= 0 && handle < 4) {
        Control_NS(states[handle].ns_red, states[handle].ns_yellow, states[handle].ns_green);
        Control_EW(states[handle].ew_red, states[handle].ew_yellow, states[handle].ew_green);
        display_LED_NS(states[handle].ns_time);
        display_LED_WE(states[handle].ew_time);
    }

    Increase_value = 0;
}


void Auto_Mode() {
    uint8_t cycle_time = Green_time_actual + Red_time_actual + Yellow_time_actual;

    // North-South logic
    if(count < Red_time_actual) {
        Control_NS(GPIO_PIN_SET, GPIO_PIN_RESET, GPIO_PIN_RESET);
        display_LED_NS(Red_time_actual - count);
    }
    else if(count < (Red_time_actual + Green_time_actual)) {
        Control_NS(GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_SET);
        display_LED_NS(Red_time_actual + Green_time_actual - count);
    }
    else if(count < cycle_time) {
        Control_NS(GPIO_PIN_RESET, GPIO_PIN_SET, GPIO_PIN_RESET);
        display_LED_NS(cycle_time - count);
    }

    if(count < Green_time_actual) {
        Control_EW(GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_SET);
        display_LED_WE(Green_time_actual - count);
    }
    else if(count < (Green_time_actual + Yellow_time_actual)) {
        Control_EW(GPIO_PIN_RESET, GPIO_PIN_SET, GPIO_PIN_RESET);
        display_LED_WE(Green_time_actual + Yellow_time_actual - count);
    }
    else if(count < cycle_time) {
        Control_EW(GPIO_PIN_SET, GPIO_PIN_RESET, GPIO_PIN_RESET);
        display_LED_WE(cycle_time - count);
    }

    count++;
    if(count >= cycle_time) count = 0;
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */

void Task_InputProcessing(void) {
    fsm_for_input_processing();
}

void Task_CheckModeChange(void) {
    static uint8_t last_mode = 0;
    uint8_t mode_changed = (Led_Mode_value != last_mode);
    if(mode_changed) {
        last_mode = Led_Mode_value;
        count = 0;
        display_LED_Mode(Led_Mode_value);
    }
}

void Task_AutoMode(void) {
    if(Led_Mode_value == MODE_AUTO ) {
        Auto_Mode();
    }
}

void Task_ConfigMode(void) {
    static uint8_t last_increase = 0;
    if(Led_Mode_value >= MODE_CONFIG_RED && Led_Mode_value <= MODE_CONFIG_GREEN) {
        if(Increase_value != last_increase) {
            Config_Mode();
            last_increase = Increase_value;
        }
    }
}

void Task_ManualMode(void) {
    static uint8_t last_handle = 0xFF;
    if(Led_Mode_value == MODE_MANUAL && handle != last_handle) {
        Manual_Mode();
        last_handle = handle;
    }
}


   int main(void) {
		HAL_Init();
		SystemClock_Config();
		MX_GPIO_Init();
		MX_TIM2_Init();
		MX_TIM1_Init();
		MX_TIM3_Init();

		HAL_TIM_Base_Start_IT(&htim2);

		SCH_Add_Task(button_reading, 0, 1);
		SCH_Add_Task(Task_InputProcessing, 0, 1);
		SCH_Add_Task(Task_CheckModeChange, 0, 5);
		SCH_Add_Task(Task_AutoMode, 0, 20);
		SCH_Add_Task(Task_ConfigMode, 0, 3);
		SCH_Add_Task(Task_ManualMode, 0, 10);

		while(1) {
			SCH_Dispatch_Tasks();
		}
	}


/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 0;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 65535;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */

}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 7999;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 9;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 7999;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 9;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, LED_MODE_A_Pin|LED_MODE_B_Pin|LED_MODE_C_Pin|LED_MODE_D_Pin
                          |WE_LED_A_Pin|WE_LED_B_Pin|WE_LED_C_Pin|WE_LED_D_Pin
                          |WE_LED_A1_Pin|WE_LED_B1_Pin|WE_LED_C1_Pin|WE_LED_D1_Pin
                          |NS_LED_A_Pin|NS_LED_B_Pin|NS_LED_C_Pin|NS_LED_D_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, WE_RED_Pin|WE_YELLOW_Pin|WE_GREEN_Pin|GPIO_PIN_13
                          |GPIO_PIN_14|GPIO_PIN_15|NS_LED_A1_Pin|NS_LED_B1_Pin
                          |NS_LED_C1_Pin|NS_LED_D1_Pin|NS_RED_Pin|NS_YELLOW_Pin
                          |NS_GREEN_Pin, GPIO_PIN_RESET);

  GPIO_InitStruct.Pin = LED_MODE_A_Pin|LED_MODE_B_Pin|LED_MODE_C_Pin|LED_MODE_D_Pin
                          |WE_LED_A_Pin|WE_LED_B_Pin|WE_LED_C_Pin|WE_LED_D_Pin
                          |WE_LED_A1_Pin|WE_LED_B1_Pin|WE_LED_C1_Pin|WE_LED_D1_Pin
                          |NS_LED_A_Pin|NS_LED_B_Pin|NS_LED_C_Pin|NS_LED_D_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = Button_Select_Pin|Button_Increase_Pin|Button_Summit_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);


  GPIO_InitStruct.Pin = WE_RED_Pin|WE_YELLOW_Pin|WE_GREEN_Pin|GPIO_PIN_13
                          |GPIO_PIN_14|GPIO_PIN_15|NS_LED_A1_Pin|NS_LED_B1_Pin
                          |NS_LED_C1_Pin|NS_LED_D1_Pin|NS_RED_Pin|NS_YELLOW_Pin
                          |NS_GREEN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
