/**
 * @file    light.c
 * @brief   光照传感器驱动实现
 * @note    使用BH1750光照传感器，I2C通信
 *          传感器地址：0x46（7位地址）
 *          测量命令：0x10（连续高分辨率模式）
 *          数据格式：2字节，高字节在前
 *          计算公式：实际值 = 原始值 / 1.2
 */

#include "light.h"

#define COMMAND_MODE  0x10  // 测量命令：连续高分辨率模式
#define ADDRESS  0x46      // BH1750的I2C地址
#define SEND_LEN  1        // 发送数据长度
#define RECEIVE_LEN  2     // 接收数据长度

/**
 * @brief  幂函数（底数都>=0）
 * @param  base: 底数
 * @param  index: 指数
 * @retval base的index次幂
 * @note   用于计算二进制数据对应的十进制值
 */
int power(uint8_t base, uint8_t index) {
  int result = 1;
  if (index == 0) {
    return 1;
  }
  for (uint8_t i = 0; i < index; i++) {
    result *= base;
  }
  return result;
}

/**
 * @brief  获取光照强度值
 * @note   测量流程：
 *         1. 发送测量命令（0x10）到传感器
 *         2. 读取2字节原始数据
 *         3. 合并高低字节为16位数据
 *         4. 逐位解析计算原始值
 *         5. 除以1.2得到实际光照值（lux）
 *         数据格式：
 *         - 高字节：receive_light_data[0]
 *         - 低字节：receive_light_data[1]
 *         - 合并：(高字节 << 8) | 低字节
 *         注意：原始值需要除以1.2才能得到实际lux值
 * @param  无
 * @retval 光照强度值，单位：lux（1-65535）
 * @usage  在任务中周期性调用：
 *         while (1) {
 *           uint16_t light = Light_Get();
 *           printf("光照: %d lux\n", light);
 *           osDelay(1000);
 *         }
 */
// 传感器分辨率为1-65535
uint16_t Light_Get(void) {
  uint8_t command_data = COMMAND_MODE;
  uint8_t receive_light_data[2] = {0};
  if (I2C_WriteData(ADDRESS, &command_data,SEND_LEN) == 0) {
    if (I2C_ReadDate(ADDRESS, receive_light_data,RECEIVE_LEN) == 0) {
      uint16_t light_result = 0;
      // 合并高低字节为16位数据
      const uint16_t combined_data = (receive_light_data[0] << 8) | receive_light_data[1];
      // 逐位解析计算原始值
      for (uint8_t i = 0; i < 16; i++) {
        if (((combined_data >> i) & 0x01) == 1) {
          light_result += power(2, i);
        }
      }
      // 除以1.2得到实际光照值
      return (uint16_t)(light_result / 1.2);
    }
  }
  return 0;  // 读取失败返回0
}
