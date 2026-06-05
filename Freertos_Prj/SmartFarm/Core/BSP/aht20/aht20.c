/**
 * @file    aht20.c
 * @brief   AHT20温湿度传感器驱动实现
 * @note    AHT20使用I2C协议通信，需要配置I2C1
 *          数据格式：6字节，包含状态位、湿度和温度数据
 *          湿度：20位，精度0.00001%RH
 *          温度：20位，精度0.00001℃
 */

#include "aht20.h"

#define AHT20_ADDRESS 0x70  // AHT20的I2C地址（7位）

uint8_t readBuffer[6] = {0};

/**
 * @brief  初始化AHT20
 * @note   初始化流程：
 *         1. 等待40ms让传感器上电稳定
 *         2. 读取状态寄存器（1字节）
 *         3. 检查校准位（bit3）是否已设置
 *         4. 如果未设置，发送校准命令（0xBE, 0x08, 0x00）
 *         校准命令用于初始化传感器内部校准参数
 */
void AHT20_Init()
{
  uint8_t readBuffer;
  HAL_Delay(40);  // 等待传感器上电稳定
  HAL_I2C_Master_Receive(&hi2c1, AHT20_ADDRESS, &readBuffer, 1, HAL_MAX_DELAY);
  if ((readBuffer & 0x08) == 0x00)  // 检查校准位是否已设置
  {
    uint8_t sendBuffer[3] = {0xBE, 0x08, 0x00};  // 校准命令
    HAL_I2C_Master_Transmit(&hi2c1, AHT20_ADDRESS, sendBuffer, 3, HAL_MAX_DELAY);
  }
}

/**
 * @brief  获取温度和湿度
 * @param  Temperature: 存储获取到的温度，单位：℃
 * @param  Humidity: 存储获取到的湿度，单位：%RH
 * @note   测量流程：
 *         1. 发送测量命令（0xAC, 0x33, 0x00）
 *         2. 等待75ms完成测量
 *         3. 读取6字节数据
 *         4. 解析状态位、湿度和温度
 *         数据格式：
 *         - 字节0：状态位，bit7=1表示忙，bit3=1表示已校准
 *         - 字节1-2：湿度数据（20位）
 *         - 字节3-5：温度数据（20位）
 *         计算公式：
 *         - 湿度 = 湿度原始值 × 100 / 2^20
 *         - 温度 = 温度原始值 × 200 / 2^20 - 50
 */
void AHT20_Read(float *Temperature, float *Humidity)
{
  uint8_t sendBuffer[3] = {0xAC, 0x33, 0x00};  // 测量命令
  uint8_t readBuffer[6] = {0};

  HAL_I2C_Master_Transmit(&hi2c1, AHT20_ADDRESS, sendBuffer, 3, HAL_MAX_DELAY);
  HAL_Delay(75);  // 等待测量完成
  HAL_I2C_Master_Receive(&hi2c1, AHT20_ADDRESS, readBuffer, 6, HAL_MAX_DELAY);

  if ((readBuffer[0] & 0x80) == 0x00)  // 检查状态位，确保测量完成
  {
    uint32_t data = 0;
    // 解析湿度数据（20位）
    data = ((uint32_t)readBuffer[3] >> 4) + ((uint32_t)readBuffer[2] << 4) + ((uint32_t)readBuffer[1] << 12);
    *Humidity = data * 100.0f / (1 << 20);  // 转换为百分比

    // 解析温度数据（20位）
    data = (((uint32_t)readBuffer[3] & 0x0F) << 16) + ((uint32_t)readBuffer[4] << 8) + (uint32_t)readBuffer[5];
    *Temperature = data * 200.0f / (1 << 20) - 50;  // 转换为摄氏度
  }
}