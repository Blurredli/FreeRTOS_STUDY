/**
 * @file    key.h
 * @brief   按键驱动头文件
 * @note    支持两个按键：KEY1和KEY3
 *          按键采用GPIO中断或轮询方式检测
 *          内置消抖处理（10ms延时）
 *          使用静态变量实现单次点击检测
 */

#ifndef SMARTFARM_KEY_H
#define SMARTFARM_KEY_H

#include "main.h"
#define delay(ms) osDelay(ms)  // 使用FreeRTOS的osDelay进行延时

/**
 * @brief  检测KEY1是否被单次点击
 * @note   使用静态变量实现单次点击检测
 *         按下时返回1，释放后重置状态
 *         内置10ms消抖处理
 * @param  无
 * @retval 1: 按键被点击，0: 未点击
 * @usage  if (isKey1Clicked()) {
 *           // 处理按键事件
 *         }
 */
uint8_t isKey1Clicked();

/**
 * @brief  检测KEY3是否被单次点击
 * @note   使用静态变量实现单次点击检测
 *         按下时返回1，释放后重置状态
 *         内置10ms消抖处理
 * @param  无
 * @retval 1: 按键被点击，0: 未点击
 * @usage  if (isKey3Clicked()) {
 *           // 处理按键事件
 *         }
 */
uint8_t isKey3Clicked();

#endif //SMARTFARM_KEY_H
