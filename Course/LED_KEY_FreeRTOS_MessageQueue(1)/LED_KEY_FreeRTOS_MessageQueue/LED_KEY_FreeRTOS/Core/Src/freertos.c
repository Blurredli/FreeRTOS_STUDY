/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "gpio.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/**
  * @brief  任务优先级定义
  * @note   osPriorityLow < osPriorityLow1 < osPriorityNormal
  *         TaskKey(按键任务)优先级最高，确保按键响应及时
  *         TaskLED(LED任务)次之
  *         defaultTask(默认任务)优先级最低
  */
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
/**
  * @brief  消息队列数据说明
  * @note   队列元素类型: uint8_t (1字节)
  *         队列长度: 16个消息
  *         用途: 按键任务 -> LED任务 的消息传递
  */
/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;           /* 默认任务句柄 */
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",                 /* 任务名称 */
  .stack_size = 128 * 4,                 /* 任务栈大小: 512字节 */
  .priority = (osPriority_t) osPriorityLow, /* 任务优先级: 低优先级 */
};
/* Definitions for TaskLED */
osThreadId_t TaskLEDHandle;              /* LED控制任务句柄 */
const osThreadAttr_t TaskLED_attributes = {
  .name = "TaskLED",                     /* 任务名称 */
  .stack_size = 128 * 4,                 /* 任务栈大小: 512字节 */
  .priority = (osPriority_t) osPriorityLow1, /* 任务优先级: 低+1优先级 */
};
/* Definitions for TaskKey */
osThreadId_t TaskKeyHandle;              /* 按键扫描任务句柄 */
const osThreadAttr_t TaskKey_attributes = {
  .name = "TaskKey",                     /* 任务名称 */
  .stack_size = 128 * 4,                 /* 任务栈大小: 512字节 */
  .priority = (osPriority_t) osPriorityNormal, /* 任务优先级: 正常优先级 */
};
/* Definitions for myQueue */
osMessageQueueId_t myQueueHandle;        /* 消息队列句柄 */
const osMessageQueueAttr_t myQueue_attributes = {
  .name = "myQueue"                      /* 队列名称 */
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void StartTaskLED(void *argument);
void StartTaskKey(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* creation of myQueue */
  myQueueHandle = osMessageQueueNew (16, sizeof(uint8_t), &myQueue_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of TaskLED */
  TaskLEDHandle = osThreadNew(StartTaskLED, NULL, &TaskLED_attributes);

  /* creation of TaskKey */
  TaskKeyHandle = osThreadNew(StartTaskKey, NULL, &TaskKey_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /**
    * @brief  默认任务主循环
    * @note   空闲任务，仅作延时等待
    * @param  argument: 任务参数（未使用）
    * @retval None
    */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);  /* 延时1ms，让出CPU */
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_StartTaskLED */
/**
* @brief Function implementing the TaskLED thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTaskLED */
void StartTaskLED(void *argument)
{
  /* USER CODE BEGIN StartTaskLED */
  /**
    * @brief  LED控制任务主循环
    * @note   实现LED灯循环移位显示，可通过按键K1改变移位方向
    * @param  argument: 任务参数（未使用）
    * @retval None
    */
  /* Infinite loop */
  uint8_t sta = 0x01;           /* LED状态变量，初始L1亮(bit0=1) */
  uint8_t key = 0x00;           /* 按键消息接收变量 */
  uint8_t dir = 1;              /* 移位方向: 1=左移(向上), 0=右移(向下) */
  
  for(;;){
    SetLeds(sta);               /* 更新LED显示状态 */
    
    /* 从消息队列接收按键消息，超时时间10ms */
    osMessageQueueGet(myQueueHandle, &key, 0, 10);
    
    /* 判断是否收到KEY1按键消息 */
    if (key == KEY1) {
      dir = !dir;               /* 切换移位方向 */
      key = 0x00;               /* 清除按键标志 */
    }
    
    /* 根据方向控制LED移位 */
    if (dir) {
      /* 左移: L1 -> L2 -> L3 -> L1... */
      if (sta < 0x04)
        sta <<= 1;
      else
        sta = 0x01;             /* 回到L1 */
    } else {
      /* 右移: L3 -> L2 -> L1 -> L3... */
      if (sta > 0x01)
        sta >>= 1;
      else
        sta = 0x04;             /* 回到L3 */
    }
    
    osDelay(1000);              /* 延时1秒，控制移位速度 */
  }
  /* USER CODE END StartTaskLED */
}

/* USER CODE BEGIN Header_StartTaskKey */
/**
* @brief Function implementing the TaskKey thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTaskKey */
void StartTaskKey(void *argument)
{
  /* USER CODE BEGIN StartTaskKey */
  /**
    * @brief  按键扫描任务主循环
    * @note   扫描按键状态，将按键消息发送到消息队列
    * @param  argument: 任务参数（未使用）
    * @retval None
    */
  /* Infinite loop */
  uint8_t key = 0x00;           /* 按键状态变量 */
  
  for(;;){
    key = ScanKey();            /* 扫描按键（带软件消抖） */
    
    if (key) {
      /* 按键按下，发送消息到队列 */
      osMessageQueuePut(myQueueHandle, &key, 0, 0);
      
      /* 等待按键释放，防止重复触发 */
      while (ScanKey() > 0);
    }
    
    osDelay(1);                 /* 延时1ms，降低扫描频率 */
  }
}
  /* USER CODE END StartTaskKey */
  /* USER CODE END StartTaskKey */

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */