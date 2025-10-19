/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : freertos.c
  * @brief          : Code for FreeRTOS applications
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private variables ---------------------------------------------------------*/
/* Task handles are defined in main.c */

/* Private function prototypes -----------------------------------------------*/
/* Task prototypes are defined in main.c */

/* Hook functions ------------------------------------------------------------*/
__weak void vApplicationIdleHook( void )
{
    /* Idle task hook - called on each iteration of idle task */
    /* Can be used for power management or low priority tasks */
}

__weak void vApplicationTickHook( void )
{
    /* Tick hook - called every SysTick interrupt */
    /* Keep this function short and fast */
}

__weak void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    /* Called on stack overflow - critical error */
    /* Disable interrupts and halt system */
    __disable_irq();
    while(1);
}

__weak void vApplicationMallocFailedHook(void)
{
    /* Called if pvPortMalloc fails - critical error */
    /* Disable interrupts and halt system */
    __disable_irq();
    while(1);
}

/* GetIdleTaskMemory ---------------------------------------------------------*/
static StaticTask_t xIdleTaskTCBBuffer;
static StackType_t xIdleStack[configMINIMAL_STACK_SIZE];

void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer,
                                    StackType_t **ppxIdleTaskStackBuffer,
                                    uint32_t *pulIdleTaskStackSize )
{
    *ppxIdleTaskTCBBuffer = &xIdleTaskTCBBuffer;
    *ppxIdleTaskStackBuffer = &xIdleStack[0];
    *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
}

/* GetTimerTaskMemory --------------------------------------------------------*/
static StaticTask_t xTimerTaskTCBBuffer;
static StackType_t xTimerStack[configTIMER_TASK_STACK_DEPTH];

void vApplicationGetTimerTaskMemory( StaticTask_t **ppxTimerTaskTCBBuffer,
                                     StackType_t **ppxTimerTaskStackBuffer,
                                     uint32_t *pulTimerTaskStackSize )
{
    *ppxTimerTaskTCBBuffer = &xTimerTaskTCBBuffer;
    *ppxTimerTaskStackBuffer = &xTimerStack[0];
    *pulTimerTaskStackSize = configTIMER_TASK_STACK_DEPTH;
}

/* FreeRTOS Application Tasks -----------------------------------------------*/
/* Task implementations are in main.c */

/* USER CODE BEGIN Application */
/* Buraya ek task veya user kodları ekleyebilirsin */
/* USER CODE END Application */
