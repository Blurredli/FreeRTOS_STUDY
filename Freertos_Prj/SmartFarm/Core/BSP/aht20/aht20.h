/**
 * @file    aht20.h
 * @brief   AHT20温湿度传感器驱动头文件
 * @note    AHT20是一款高精度、低功耗的数字温湿度传感器
 *          支持I2C通信，测量范围：温度-40~85℃，湿度0~100%RH
 *          精度：温度±0.3℃，湿度±2%RH
 *          通信地址：0x70（7位地址）
 */

#ifndef __DHT20_H__
#define __DHT20_H__

#include "i2c.h"
#include "main.h"

/**
 * @brief  初始化AHT20传感器
 * @note   需要上电后等待40ms再调用此函数
 *         如果传感器校准位未设置，会自动发送校准命令
 * @param  无
 * @retval 无
 * @usage  在系统初始化完成后调用：AHT20_Init();
 */
void AHT20_Init();

/**
 * @brief  获取温度和湿度
 * @param  Temperature: 指向存储温度值的指针，单位：℃
 * @param  Humidity: 指向存储湿度值的指针，单位：%RH
 * @note   调用前需要先发送测量命令（0xAC, 0x33, 0x00）
 *         等待75ms后读取6字节数据
 *         数据格式：状态位 + 湿度(20位) + 温度(20位)
 * @retval 无
 * @usage  float temp, humi;
 *         AHT20_Read(&temp, &humi);
 *         printf("温度: %.1f℃, 湿度: %.1f%%\n", temp, humi);
 */
void AHT20_Read(float *Temperature, float *Humidity);

#endif
