/**
 * @file    light.h
 * @brief   光照传感器驱动头文件
 * @note    支持BH1750光照传感器，I2C通信
 *          测量范围：1-65535 lux
 *          分辨率：1 lux
 *          使用软件I2C实现（light_i2c模块）
 */

#ifndef SMARTFARM_LIGHT_H
#define SMARTFARM_LIGHT_H
#include "light_i2c.h"

/**
 * @brief  获取光照强度值
 * @note   读取BH1750传感器的光照数据
 *         返回值范围：1-65535 lux
 *         测量精度：±1 lux
 *         读取流程：
 *         1. 发送测量命令（0x10）
 *         2. 读取2字节数据
 *         3. 解析并返回光照值
 * @param  无
 * @retval 光照强度值，单位：lux
 * @usage  uint16_t light = Light_Get();
 *         printf("光照强度: %d lux\n", light);
 */
uint16_t Light_Get(void);
#endif //SMARTFARM_LIGHT_H
