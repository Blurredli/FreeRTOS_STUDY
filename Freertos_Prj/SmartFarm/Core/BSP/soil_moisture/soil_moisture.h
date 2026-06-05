/**
 * @file    soil_moisture.h
 * @brief   土壤湿度传感器驱动头文件
 * @note    使用模拟量检测土壤湿度
 *          传感器原理：土壤湿度增加导致电阻减小
 *          通过ADC测量电压变化来检测湿度
 *          测量范围：0-100（相对值）
 *          硬件连接：
 *          - ADC通道：hadc2
 */

#ifndef SMARTFARM_SOILMOISTURE_H
#define SMARTFARM_SOILMOISTURE_H
#include "main.h"

/**
 * @brief  初始化土壤湿度传感器
 * @note   启动ADC2，准备进行模拟量采集
 *         需要在系统初始化后调用
 * @param  无
 * @retval 无
 * @usage  SoilMoisture_init();  // 初始化传感器
 */
void SoilMoisture_init(void);

/**
 * @brief  获取土壤湿度值
 * @note   读取ADC值并转换为土壤湿度
 *         返回值范围：0-100
 *         - 0：干燥
 *         - 100：湿润
 *         注意：此值仅为相对值，无法精确表示湿度百分比
 *         传感器特性：
 *         - 干燥时：传感器电阻大，ADC值高
 *         - 湿润时：传感器电阻小，ADC值低
 *         计算公式：湿度值 = 100 - ADC值/40
 * @param  无
 * @retval 土壤湿度值（0-100）
 * @usage  uint16_t humidity = SoilMoisture_Get();
 *         if (humidity < 30) {
 *           // 土壤干燥，需要浇水
 *         }
 */
uint16_t SoilMoisture_Get();

#endif //SMARTFARM_SOILMOISTURE_H
