/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.c
  * @brief   This file provides code for the configuration
  *          of all used GPIO pins.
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
#include "gpio.h"

/* USER CODE BEGIN 0 */
/**
  * @brief  按键定义宏
  * @note   KEY1~KEY3 分别对应三个按键的位掩码
  */
#define KEY1    (1 << 0)   /* 按键1 位掩码 */
#define KEY2    (1 << 1)   /* 按键2 位掩码 */
#define KEY3    (1 << 2)   /* 按键3 位掩码 */
/* USER CODE END 0 */

/*----------------------------------------------------------------------------*/
/* Configure GPIO                                                             */
/*----------------------------------------------------------------------------*/
/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/** Configure pins as
        * Analog
        * Input
        * Output
        * EVENT_OUT
        * EXTI
*/
void MX_GPIO_Init(void)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, L3_Pin|L2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(L1_GPIO_Port, L1_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : K2_Pin K3_Pin K1_Pin */
  GPIO_InitStruct.Pin = K2_Pin|K3_Pin|K1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : L3_Pin L2_Pin */
  GPIO_InitStruct.Pin = L3_Pin|L2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pin : L1_Pin */
  GPIO_InitStruct.Pin = L1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(L1_GPIO_Port, &GPIO_InitStruct);

}

/* USER CODE BEGIN 2 */
/**
  * @brief  设置LED灯状态
  * @param  dat: 8位数据，低3位分别控制L1、L2、L3
  * @note   bit0 -> L1, bit1 -> L2, bit2 -> L3
  *         对应位为1时LED亮，为0时LED灭
  * @retval None
*/
void SetLeds(uint8_t dat) {
HAL_GPIO_WritePin(L1_GPIO_Port, L1_Pin, 
				 (dat & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
HAL_GPIO_WritePin(L2_GPIO_Port, L2_Pin, 
				 (dat & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
HAL_GPIO_WritePin(L3_GPIO_Port, L3_Pin, 
				 (dat & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);

}

/**
  * @brief  扫描按键状态（带软件消抖）
  * @note   支持K1、K2、K3三个按键的扫描
  *         采用10ms软件消抖，防止抖动导致误触发
  * @retval 返回按键状态位掩码
  *         KEY1(0x01) - 按键1按下
  *         KEY2(0x02) - 按键2按下
  *         KEY3(0x04) - 按键3按下
  *         0 - 无按键按下
*/
uint8_t ScanKey(void) {
uint8_t key = 0;
if (HAL_GPIO_ReadPin(K1_GPIO_Port, K1_Pin) == GPIO_PIN_RESET)	
  key |= KEY1;
if (HAL_GPIO_ReadPin(K2_GPIO_Port, K2_Pin) == GPIO_PIN_RESET)	
  key |= KEY2;
if (HAL_GPIO_ReadPin(K3_GPIO_Port, K3_Pin) == GPIO_PIN_RESET)	
  key |= KEY3;


if (key > 0){
  osDelay(10);		// 软件消抖：延时10ms后再次检测
  uint8_t key2 = 0;
  if (HAL_GPIO_ReadPin(K1_GPIO_Port, K1_Pin) == GPIO_PIN_RESET)	
	key2 |= KEY1;
  if (HAL_GPIO_ReadPin(K2_GPIO_Port, K2_Pin) == GPIO_PIN_RESET)	
	key2 |= KEY2;
  if (HAL_GPIO_ReadPin(K3_GPIO_Port, K3_Pin) == GPIO_PIN_RESET)	
	key2 |= KEY3;
  
  if (key == key2)
	return key;
  else
	return 0;
}
return 0;
}
/* USER CODE END 2 */
