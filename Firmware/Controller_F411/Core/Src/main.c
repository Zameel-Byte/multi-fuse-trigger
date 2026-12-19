/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "usb_device.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "pwm_input.h"
#include "safety.h"
#include "led_control.h"
#include "usb_debug.h"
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
CRC_HandleTypeDef hcrc;

TIM_HandleTypeDef htim2;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_CRC_Init(void);
static void MX_TIM2_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
#define STATUS_BLINK_INTERVAL_MS    200U
#define STATUS_PAUSE_INTERVAL_MS   1000U

static uint8_t blinkCount = 0;
static uint8_t statusLedState = 0;
static uint8_t pauseActive = 0;

static uint32_t lastStatusUpdate = 0;

static void StatusLED_Update(uint8_t currentMode)
{
    uint32_t now = HAL_GetTick();

    /* Wait for the pause after a completed blink group */
    if (pauseActive)
    {
        if ((uint32_t)(now - lastStatusUpdate) >=
            STATUS_PAUSE_INTERVAL_MS)
        {
            pauseActive = 0;
            blinkCount = 0;
            statusLedState = 0;
            LED_StatusOff();
            lastStatusUpdate = now;
        }

        return;
    }

    if ((uint32_t)(now - lastStatusUpdate) <
        STATUS_BLINK_INTERVAL_MS)
    {
        return;
    }

    lastStatusUpdate = now;

    if (!statusLedState)
    {
        /* Turn status LED ON */
        statusLedState = 1;
        blinkCount++;

        LED_StatusOn();
    }
    else
    {
        /* Turn status LED OFF */
        statusLedState = 0;

        LED_StatusOff();

        if (blinkCount >= currentMode)
        {
            pauseActive = 1;
            lastStatusUpdate = now;
        }
    }
}

static void StatusLED_Reset(void)
{
    blinkCount = 0U;
    statusLedState = 0U;
    pauseActive = 0U;
    lastStatusUpdate = HAL_GetTick();

    LED_StatusOff();
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_CRC_Init();
  MX_TIM2_Init();
  MX_USB_DEVICE_Init();
  /* USER CODE BEGIN 2 */
  /* Start the 1 MHz TIM2 counter */
  if (HAL_TIM_Base_Start(&htim2) != HAL_OK)
  {
      Error_Handler();
  }

  /* Initialize channel outputs and force them OFF */
  LED_Init();

  /* Initialize PWM input capture */
  PWM_Input_Init();

  /* Initialize safety state */
  Safety_Init();

  /* Clear pending EXTI flags before enabling interrupts */
  __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_14 | GPIO_PIN_15);

  /* Enable PB14 and PB15 EXTI interrupts */
  HAL_NVIC_SetPriority(EXTI15_10_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);

  USB_DebugPrint("SYSTEM: STARTUP\r\n");
  USB_DebugPrint("SYSTEM: SAFE MODE\r\n");
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  uint8_t mode = 1U;
  uint8_t triggerHigh = 0U;
  uint8_t lastTriggerHigh = 0U;
  uint8_t wasActive = 0U;

  uint32_t lastModeRead = 0U;
  uint32_t lastDebugPrint = 0U;
  while (1)
  {
      Safety_Update();
      /* USB diagnostic output every 500 ms */
//      PWM_EdgeCounters_t edges;
//      PWM_Input_GetEdgeCounters(&edges);
//
//      char edge_msg[128];
//
//      snprintf(edge_msg, sizeof(edge_msg),
//               "EDGE: TRI R:%lu F:%lu | MOD R:%lu F:%lu\r\n",
//               (unsigned long)edges.trigger_rising,
//               (unsigned long)edges.trigger_falling,
//               (unsigned long)edges.mode_rising,
//               (unsigned long)edges.mode_falling);
//
//      USB_DebugPrint(edge_msg);
      LED_Update();
      if ((uint32_t)(HAL_GetTick() - lastDebugPrint) >= 500U)
      {
          lastDebugPrint = HAL_GetTick();

          PWM_InputStatus_t debug_pwm;
          PWM_EdgeCounters_t debug_edges;

          PWM_Input_GetStatus(&debug_pwm);
          PWM_Input_GetEdgeCounters(&debug_edges);

          USB_DebugPrintStatus(
              debug_pwm.trigger_us,
              debug_pwm.mode_us,
              debug_pwm.trigger_valid,
              debug_pwm.mode_valid,
              debug_pwm.trigger_frames,
              debug_pwm.mode_frames,
              debug_edges.trigger_rising,
              debug_edges.trigger_falling,
              debug_edges.mode_rising,
              debug_edges.mode_falling,
              (uint8_t)Safety_GetState()
          );
      }

      if (Safety_IsActive())
      {
          /* First iteration after entering ACTIVE */
          if (!wasActive)
          {
              wasActive = 1U;

              triggerHigh = 0U;
              lastTriggerHigh = 0U;

              StatusLED_Reset();

              /* Allow an immediate first mode reading */
              lastModeRead = HAL_GetTick() - 100U;
          }

          PWM_InputStatus_t pwm;
          PWM_Input_GetStatus(&pwm);

          /* Read mode every 100 ms: CH3 / PB14 */
          if ((uint32_t)(HAL_GetTick() - lastModeRead) >= 100U)
          {
              lastModeRead = HAL_GetTick();

              if (pwm.mode_us > 800U)
              {
                  if (pwm.mode_us < 1200U)
                  {
                      mode = 1U;
                  }
                  else if (pwm.mode_us > 1800U)
                  {
                      mode = 3U;
                  }
                  else
                  {
                      mode = 2U;
                  }
              }
          }

          /* Read trigger: CH2 / PB15 */
          if (pwm.trigger_us > 1800U)
          {
              triggerHigh = 1U;
          }
          else if (pwm.trigger_us < 1200U)
          {
              triggerHigh = 0U;
          }
          else
          {
              triggerHigh = lastTriggerHigh;
          }

          /* Trigger rising edge */
          if (triggerHigh && !lastTriggerHigh)
          {
              LED_LightNext(mode);
          }

          lastTriggerHigh = triggerHigh;

          /* PC13 mode indication */
          StatusLED_Update(mode);
      }
      else
      {
          /* Reset only when transitioning into SAFE */
          if (wasActive)
          {
              wasActive = 0U;

              triggerHigh = 0U;
              lastTriggerHigh = 0U;

              StatusLED_Reset();
          }
      }
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 25;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 7;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief CRC Initialization Function
  * @param None
  * @retval None
  */
static void MX_CRC_Init(void)
{

  /* USER CODE BEGIN CRC_Init 0 */

  /* USER CODE END CRC_Init 0 */

  /* USER CODE BEGIN CRC_Init 1 */

  /* USER CODE END CRC_Init 1 */
  hcrc.Instance = CRC;
  if (HAL_CRC_Init(&hcrc) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CRC_Init 2 */

  /* USER CODE END CRC_Init 2 */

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
  htim2.Init.Prescaler = 83;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 4294967295;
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
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(STATUS_LED_GPIO_Port, STATUS_LED_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, LED_8_Pin|LED_6_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, LED_7_Pin|LED_9_Pin|LED_10_Pin|LED_1_Pin
                          |LED_3_Pin|LED_4_Pin|LED_5_Pin|LED_2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : STATUS_LED_Pin */
  GPIO_InitStruct.Pin = STATUS_LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(STATUS_LED_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : LED_8_Pin LED_6_Pin */
  GPIO_InitStruct.Pin = LED_8_Pin|LED_6_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : LED_7_Pin LED_9_Pin LED_10_Pin LED_1_Pin
                           LED_3_Pin LED_4_Pin LED_5_Pin LED_2_Pin */
  GPIO_InitStruct.Pin = LED_7_Pin|LED_9_Pin|LED_10_Pin|LED_1_Pin
                          |LED_3_Pin|LED_4_Pin|LED_5_Pin|LED_2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : MODE_Pin TRIGGER_Pin */
  GPIO_InitStruct.Pin = MODE_Pin|TRIGGER_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW; //added
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    PWM_Input_EXTI_Callback(GPIO_Pin);
}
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
#ifdef USE_FULL_ASSERT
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
