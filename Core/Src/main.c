/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"
#include "FreeRTOS.h"
#include "task.h"

/* Private variables ---------------------------------------------------------*/
TaskHandle_t defaultTaskHandle;
TaskHandle_t Task1Handle;
TaskHandle_t Task2Handle;

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void MX_GPIO_Init(void);
void StartDefaultTask(void * argument);
void Task1(void * argument);
void Task2(void * argument);

int main(void)
{
  /* MCU Configuration--------------------------------------------------------*/
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();

  /* Create the default task */
  xTaskCreate(StartDefaultTask, "DefaultTask", 256, NULL, 1, &defaultTaskHandle);

  /* Create LED tasks */
  xTaskCreate(Task1, "Task1", 256, NULL, 1, &Task1Handle);
  xTaskCreate(Task2, "Task2", 256, NULL, 1, &Task2Handle);

  /* Start scheduler */
  vTaskStartScheduler();

  /* Infinite loop (should never get here) */
  while (1)
  {
  }
}

/* LED Task 1: PD12, 500 ms */
void Task1(void * argument)
{
  for(;;)
  {
    HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_12);
    vTaskDelay(500);
  }
}

/* LED Task 2: PD13, 300 ms */
void Task2(void * argument)
{
  for(;;)
  {
    HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
    vTaskDelay(300);
  }
}

/* Default task - System monitoring */
void StartDefaultTask(void * argument)
{
  for(;;)
  {
    /* System monitoring task - can be used for debug info */
    vTaskDelay(1000);
  }
}

/* System Clock Configuration */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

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

/* GPIO Initialization */
void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /* Configure GPIO pins: PD12, PD13 */
  GPIO_InitStruct.Pin = GPIO_PIN_12|GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /* Set initial state: LEDs OFF */
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12|GPIO_PIN_13, GPIO_PIN_RESET);
}

/* Error Handler */
void Error_Handler(void)
{
  /* Turn on both LEDs to indicate error */
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12|GPIO_PIN_13, GPIO_PIN_SET);
  __disable_irq();
  while (1)
  {
    /* Flash LEDs to indicate error state */
    HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_12|GPIO_PIN_13);
    for(volatile int i = 0; i < 1000000; i++);
  }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
  /* Turn on both LEDs to indicate assertion failure */
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12|GPIO_PIN_13, GPIO_PIN_SET);
  __disable_irq();
  while (1)
  {
    /* Flash LEDs to indicate assertion failure */
    HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_12|GPIO_PIN_13);
    for(volatile int i = 0; i < 500000; i++);
  }
}
#endif
