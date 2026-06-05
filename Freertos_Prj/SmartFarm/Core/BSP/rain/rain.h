/**
 * @file    rain.h
 * @brief   雨滴传感器驱动头文件
 * @note    使用模拟量检测降雨强度
 *          传感器原理：雨水打在传感器上导致电阻减小
 *          通过ADC测量电压变化来检测降雨
 *          测量范围：0-100（相对值）
 *          硬件连接：
 *          - ADC通道：hadc1
 */

#ifndef SMARTFARM_RAIN_H
#define SMARTFARM_RAIN_H
#include "main.h"

/**
 * @brief  初始化雨滴传感器
 * @note   启动ADC1，准备进行模拟量采集
 *         需要在系统初始化后调用
 * @param  无
 * @retval 无
 * @usage  Rain_init();  // 初始化传感器
 */
void Rain_init(void);

/**
 * @brief  获取降雨强度
 * @note   读取ADC值并转换为降雨强度
 *         返回值范围：0-100
 *         - 0：无雨
 *         - 100：大雨
 *         注意：此值仅为相对值，无法精确表示降雨量
 *         传感器特性：
 *         - 无雨时：传感器电阻大，ADC值高
 *         - 有雨时：传感器电阻小，ADC值低
 *         计算公式：降雨值 = 100 - ADC值/40
 * @param  无
 * @retval 降雨强度值（0-100）
 * @usage  uint16_t rain = Rain_Get();
 *         if (rain > 50) {
 *           // 检测到较大降雨
 *         }
 */
uint16_t Rain_Get();

#endif //SMARTFARM_RAIN_H
