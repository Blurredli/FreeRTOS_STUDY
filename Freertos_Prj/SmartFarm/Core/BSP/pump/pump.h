/**
 * @file    pump.h
 * @brief   水泵驱动头文件
 * @note    控制水泵的开关，用于灌溉系统
 *          使用GPIO控制继电器或MOS管驱动水泵
 *          硬件连接：
 *          - 水泵控制引脚：Pump_GPIO_Port, Pump_Pin
 *          - 高电平开启，低电平关闭
 */

#ifndef SMARTFARM_PUMP_H
#define SMARTFARM_PUMP_H
#include "main.h"

/**
 * @brief  开启水泵
 * @note   将控制引脚置高电平，启动水泵
 *         可用于自动灌溉系统
 * @param  无
 * @retval 无
 * @usage  Pump_On();  // 开始灌溉
 */
void Pump_On();

/**
 * @brief  关闭水泵
 * @note   将控制引脚置低电平，停止水泵
 *         可用于停止灌溉
 * @param  无
 * @retval 无
 * @usage  Pump_Off();  // 停止灌溉
 */
void Pump_Off();

#endif //SMARTFARM_PUMP_H