/**
 * @file    light_i2c.h
 * @brief   软件I2C驱动头文件
 * @note    使用GPIO模拟I2C时序，支持主机模式
 *          支持标准模式（100kHz）和快速模式（400kHz）
 *          硬件连接：
 *          - SCL: 时钟线
 *          - SDA: 数据线
 */

#ifndef SMARTFARM_LIGHT_I2C_H
#define SMARTFARM_LIGHT_I2C_H
#include "main.h"

/**
 * @brief  I2C写数据
 * @param  SlaveAddress: 从机地址（7位）
 * @param  Data: 要发送的数据缓冲区
 * @param  len: 数据长度
 * @note   发送流程：
 *         1. 发送起始信号
 *         2. 发送从机地址+写位
 *         3. 等待ACK
 *         4. 发送数据
 *         5. 每字节后等待ACK
 *         6. 发送停止信号
 * @retval 0: 成功，1: 失败（从机无应答）
 * @usage  uint8_t data[] = {0x10};
 *         I2C_WriteData(0x46, data, 1);
 */
uint8_t I2C_WriteData(uint8_t SlaveAddress, uint8_t *Data, uint8_t len);

/**
 * @brief  I2C读数据
 * @param  SlaveAddress: 从机地址（7位）
 * @param  Data: 接收数据缓冲区
 * @param  len: 要读取的数据长度
 * @note   接收流程：
 *         1. 发送起始信号
 *         2. 发送从机地址+读位
 *         3. 等待ACK
 *         4. 读取数据
 *         5. 每字节后发送ACK（最后一字节发送NACK）
 *         6. 发送停止信号
 * @retval 0: 成功，1: 失败（从机无应答）
 * @usage  uint8_t data[2];
 *         I2C_ReadDate(0x46, data, 2);
 */
uint8_t I2C_ReadDate(uint8_t SlaveAddress, uint8_t *Data, uint8_t len);

#endif //SMARTFARM_LIGHT_I2C_H