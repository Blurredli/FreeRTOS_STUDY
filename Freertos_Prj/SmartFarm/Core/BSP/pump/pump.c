/**
 * @file    pump.c
 * @brief   水泵驱动实现
 * @note    使用GPIO控制水泵开关
 *          硬件连接：
 *          - 控制引脚：Pump_GPIO_Port, Pump_Pin
 *          - 高电平：开启水泵
 *          - 低电平：关闭水泵
 *          应用场景：
 *          - 自动灌溉系统
 *          - 定时浇水
 *          - 土壤湿度控制
 */

#include "pump.h"

/**
 * @brief  开启水泵
 * @note   将控制引脚置高电平（GPIO_PIN_SET）
 *         启动水泵进行灌溉
 *         建议配合定时器或传感器使用，避免长时间运行
 * @param  无
 * @retval 无
 * @usage  // 自动灌溉示例
 *         if (soil_moisture < threshold) {
 *           Pump_On();
 *           osDelay(5000);  // 灌溉5秒
 *           Pump_Off();
 *         }
 */
void Pump_On(void){
  HAL_GPIO_WritePin(Pump_GPIO_Port, Pump_Pin, GPIO_PIN_SET);
}

/**
 * @brief  关闭水泵
 * @note   将控制引脚置低电平（GPIO_PIN_RESET）
 *         停止水泵运行
 * @param  无
 * @retval 无
 * @usage  Pump_Off();  // 停止灌溉
 */
void Pump_Off(void){
  HAL_GPIO_WritePin(Pump_GPIO_Port, Pump_Pin, GPIO_PIN_RESET);
}