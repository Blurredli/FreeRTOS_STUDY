/**
 * @file    key.c
 * @brief   按键驱动实现
 * @note    按键检测采用轮询方式，需要在任务中周期性调用
 *          使用静态变量实现单次点击检测，避免重复触发
 *          消抖处理：10ms延时，确保按键状态稳定
 *          按键连接方式：
 *          - KEY1: GPIOx, Pin y（低电平有效）
 *          - KEY3: GPIOx, Pin y（低电平有效）
 */

#include "key.h"
#include "cmsis_os2.h"

// 按键检测宏，低电平有效（GPIO_PIN_RESET表示按下）
#define IS_KEY1_PRESSED() (HAL_GPIO_ReadPin(KEY1_GPIO_Port, KEY1_Pin) == GPIO_PIN_RESET)
#define IS_KEY3_PRESSED() (HAL_GPIO_ReadPin(KEY3_GPIO_Port, KEY3_Pin) == GPIO_PIN_RESET)

/**
 * @brief  检测KEY1是否被单次点击
 * @note   实现原理：
 *         1. 使用静态变量pressed记录按键状态
 *         2. 当按键按下且未记录状态时，进行消抖处理
 *         3. 消抖后再次确认按键状态，返回点击事件
 *         4. 按键释放时重置状态，准备下次检测
 *         状态机：
 *         - 初始状态：pressed = 0
 *         - 按下时：pressed = 1，返回1（点击事件）
 *         - 释放时：pressed = 0，重置状态
 * @param  无
 * @retval 1: 按键被点击，0: 未点击
 * @usage  在任务循环中调用：
 *         while (1) {
 *           if (isKey1Clicked()) {
 *             // 处理KEY1点击事件
 *           }
 *           osDelay(10);
 *         }
 */
uint8_t isKey1Clicked() {
  static uint8_t pressed = 0; // 用于每次按键只返回一次点击事件
  if (IS_KEY1_PRESSED() && !pressed) {
    delay(10); // 消抖延时，等待按键状态稳定
    if (IS_KEY1_PRESSED()) {
      pressed = 1;  // 记录按键已按下
      return 1;     // 按键被点击
    }
  }
  if (pressed && !IS_KEY1_PRESSED()) {
    pressed = 0; // 按键释放，重置状态
  }
  return 0;
}

/**
 * @brief  检测KEY3是否被单次点击
 * @note   实现原理与isKey1Clicked相同，但检测KEY3
 * @param  无
 * @retval 1: 按键被点击，0: 未点击
 * @usage  在任务循环中调用：
 *         while (1) {
 *           if (isKey3Clicked()) {
 *             // 处理KEY3点击事件
 *           }
 *           osDelay(10);
 *         }
 */
uint8_t isKey3Clicked() {
  static uint8_t pressed = 0;
  if (IS_KEY3_PRESSED() && !pressed) {
    delay(10); // 消抖延时
    if (IS_KEY3_PRESSED()) {
      pressed = 1;
      return 1; // 按键被点击
    }
  }
  if (pressed && !IS_KEY3_PRESSED()) {
    pressed = 0; // 按键释放，重置状态
  }
  return 0;
}
