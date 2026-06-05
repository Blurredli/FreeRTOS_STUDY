/**
 * @file    light_i2c.c
 * @brief   软件I2C驱动实现
 * @author  keysking
 * @version 1.0
 * @date    2023-07-14
 * @note    使用GPIO模拟I2C时序，实现主机模式通信
 *          支持标准模式（100kHz）和快速模式（400kHz）
 *          硬件连接：
 *          - SCL: 时钟线，连接到GPIO
 *          - SDA: 数据线，连接到GPIO，支持开漏输出
 *          时序要求：
 *          - 起始信号：SCL高电平时，SDA从高变低
 *          - 停止信号：SCL高电平时，SDA从低变高
 *          - 数据有效性：SCL高电平时SDA保持稳定
 *          - 延时：约10us（可根据需要调整）
 */
#include "light_i2c.h"


// GPIO操作宏，用于控制SCL和SDA引脚
#define SCL_H() HAL_GPIO_WritePin(SCL_GPIO_Port, SCL_Pin, GPIO_PIN_SET)    // SCL置高
#define SCL_L() HAL_GPIO_WritePin(SCL_GPIO_Port, SCL_Pin, GPIO_PIN_RESET)  // SCL置低
#define SDA_H() HAL_GPIO_WritePin(SDA_GPIO_Port, SDA_Pin, GPIO_PIN_SET)    // SDA置高
#define SDA_L() HAL_GPIO_WritePin(SDA_GPIO_Port, SDA_Pin, GPIO_PIN_RESET)  // SDA置低

#define SDA_READ() HAL_GPIO_ReadPin(SDA_GPIO_Port, SDA_Pin)  // 读取SDA状态


/**
 * @brief  设置SDA为输入模式
 * @note   用于读取从机数据，需要配置为上拉输入
 */
void SDA_IN(void) {
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  GPIO_InitStruct.Pin = SDA_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;      // 输入模式
  GPIO_InitStruct.Pull = GPIO_PULLUP;          // 上拉
  HAL_GPIO_Init(SDA_GPIO_Port, &GPIO_InitStruct);
}

/**
 * @brief  设置SDA为输出模式
 * @note   用于发送数据，配置为开漏输出（支持线与逻辑）
 */
void SDA_OUT(void) {
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  GPIO_InitStruct.Pin = SDA_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;  // 开漏输出
  GPIO_InitStruct.Pull = GPIO_PULLUP;          // 上拉
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW; // 低速
  HAL_GPIO_Init(SDA_GPIO_Port, &GPIO_InitStruct);
}


/**
 * @brief  I2C延时函数
 * @note   约10us延时，用于满足I2C时序要求
 *         可根据实际系统时钟调整循环次数
 */
void I2C_Delay(void) {
  uint8_t i = 0;
  for (i = 0; i < 10; i++);  // 约10us延时
}

/**
 * @brief  I2C起始信号
 * @note   起始条件：SCL为高电平时，SDA产生下降沿
 *         时序：SDA_H -> SCL_H -> 延时 -> SDA_L -> 延时 -> SCL_L -> 延时
 *         用于通知从机通信开始
 */
void I2C_Start(void) {
  SDA_OUT();  // 设置SDA为输出
  SDA_H();    // SDA置高
  SCL_H();    // SCL置高
  I2C_Delay();
  SDA_L();    // SDA置低（产生下降沿）
  I2C_Delay();
  SCL_L();    // SCL置低
  I2C_Delay();
}

/**
 * @brief  I2C停止信号
 * @note   停止条件：SCL为高电平时，SDA产生上升沿
 *         时序：SCL_L -> SDA_L -> 延时 -> SCL_H -> SDA_H -> 延时
 *         用于通知从机通信结束
 */
void I2C_Stop(void) {
  SDA_OUT();  // 设置SDA为输出
  SCL_L();    // SCL置低
  SDA_L();    // SDA置低
  I2C_Delay();
  SCL_H();    // SCL置高
  SDA_H();    // SDA置高（产生上升沿）
  I2C_Delay();
}

/**
 * @brief  I2C发送ACK信号
 * @note   ACK（应答）：接收方在第9个时钟周期拉低SDA
 *         用于确认数据接收成功
 */
void I2C_Ack(void) {
  SCL_L();    // SCL置低
  SDA_OUT();  // 设置SDA为输出
  SDA_L();    // SDA置低（ACK）
  I2C_Delay();
  SCL_H();    // SCL置高
  I2C_Delay();
  SCL_L();    // SCL置低
  I2C_Delay();
}

/**
 * @brief  I2C发送NACK信号
 * @note   NACK（非应答）：接收方在第9个时钟周期保持SDA高
 *         用于通知发送方停止发送（通常在读取最后一字节时使用）
 */
void I2C_NAck(void) {
  SCL_L();    // SCL置低
  SDA_OUT();  // 设置SDA为输出
  SDA_H();    // SDA置高（NACK）
  I2C_Delay();
  SCL_H();    // SCL置高
  I2C_Delay();
  SCL_L();    // SCL置低
  I2C_Delay();
}

/**
 * @brief  I2C等待ACK信号
 * @note   主机发送数据后，需要等待从机应答
 *         在第9个时钟周期读取SDA状态：
 *         - SDA低：从机应答（ACK）
 *         - SDA高：从机无应答（NACK）
 *         超时处理：等待250次后停止通信
 * @retval 0: 收到ACK，1: 超时或收到NACK
 */
uint8_t I2C_WaitAck(void) {
  uint8_t ucErrTime = 0;
  SDA_IN();   // 设置SDA为输入
  SDA_H();    // SDA置高（释放总线）
  I2C_Delay();
  SCL_H();    // SCL置高
  I2C_Delay();
  while (SDA_READ()) {  // 等待SDA变低（ACK）
    ucErrTime++;
    if (ucErrTime > 250) {  // 超时处理
      I2C_Stop();           // 发送停止信号
      return 1;             // 返回失败
    }
  }
  SCL_L();    // SCL置低
  I2C_Delay();
  return 0;   // 返回成功
}

/**
 * @brief  I2C发送一个字节
 * @param  SendByte: 要发送的字节数据
 * @note   发送顺序：MSB先发（最高位优先）
 *         时序：
 *         1. SCL置低，准备数据
 *         2. 根据bit7设置SDA
 *         3. SCL置高，数据有效
 *         4. SCL置低，准备下一位
 *         重复8次发送完整字节
 */
void I2C_SendByte(uint8_t SendByte) {
  uint8_t i = 0;
  SDA_OUT();  // 设置SDA为输出
  SCL_L();    // SCL置低
  for (i = 0; i < 8; i++) {
    if (SendByte & 0x80)  // 检查最高位
      SDA_H();            // 发送1
    else
      SDA_L();            // 发送0
    SendByte <<= 1;       // 左移一位
    I2C_Delay();
    SCL_H();              // SCL置高，数据有效
    I2C_Delay();
    SCL_L();              // SCL置低
    I2C_Delay();
  }
}

/**
 * @brief  I2C接收一个字节
 * @note   接收顺序：MSB先收（最高位优先）
 *         时序：
 *         1. SCL置低
 *         2. SCL置高，读取SDA
 *         3. 左移并保存数据
 *         4. 重复8次接收完整字节
 * @retval 接收到的字节数据
 */
uint8_t I2C_ReadByte(void) {
  uint8_t i = 0, ReceiveByte = 0;
  SDA_IN();   // 设置SDA为输入
  for (i = 0; i < 8; i++) {
    SCL_L();    // SCL置低
    I2C_Delay();
    SCL_H();    // SCL置高
    ReceiveByte <<= 1;  // 左移一位
    if (SDA_READ()) ReceiveByte++;  // 读取SDA并累加
    I2C_Delay();
  }
  SCL_L();    // SCL置低
  return ReceiveByte;
}

/**
 * @brief  I2C写数据
 * @param  SlaveAddress: 从机地址（7位）
 * @param  Data: 要发送的数据缓冲区
 * @param  len: 数据长度
 * @note   写数据流程：
 *         1. 发送起始信号
 *         2. 发送从机地址（7位地址 + 写位0）
 *         3. 等待ACK
 *         4. 逐字节发送数据
 *         5. 每字节后等待ACK
 *         6. 发送停止信号
 * @retval 0: 成功，1: 失败
 */
uint8_t I2C_WriteData(uint8_t SlaveAddress, uint8_t *Data, uint8_t len) {
  uint8_t i = 0;
  I2C_Start();                // 发送起始信号
  I2C_SendByte(SlaveAddress); // 发送从机地址
  if (I2C_WaitAck()) {        // 等待ACK
    I2C_Stop();               // 无应答，发送停止
    return 1;
  }
  for (i = 0; i < len; i++) {
    I2C_SendByte(Data[i]);    // 发送数据字节
    if (I2C_WaitAck()) {      // 等待ACK
      I2C_Stop();             // 无应答，发送停止
      return 1;
    }
  }
  I2C_Stop();                 // 发送停止信号
  return 0;
}

/**
 * @brief  I2C读数据
 * @param  SlaveAddress: 从机地址（7位）
 * @param  Data: 接收数据缓冲区
 * @param  len: 要读取的数据长度
 * @note   读数据流程：
 *         1. 发送起始信号
 *         2. 发送从机地址（7位地址 + 读位1）
 *         3. 等待ACK
 *         4. 逐字节读取数据
 *         5. 每字节后发送ACK（最后一字节发送NACK）
 *         6. 发送停止信号
 *         注意：读位是地址+1（最低位为1表示读）
 * @retval 0: 成功，1: 失败
 */
uint8_t I2C_ReadDate(uint8_t SlaveAddress, uint8_t *Data, uint8_t len) {
  uint8_t i = 0;
  I2C_Start();                    // 发送起始信号
  I2C_SendByte(SlaveAddress + 1); // 发送从机地址+读位
  if (I2C_WaitAck()) {            // 等待ACK
    I2C_Stop();                   // 无应答，发送停止
    return 1;
  }
  for (i = 0; i < len; i++) {
    Data[i] = I2C_ReadByte();     // 读取数据字节
    if (i == (len - 1))
      I2C_NAck();                 // 最后一字节发送NACK
    else
      I2C_Ack();                  // 其他字节发送ACK
  }
  I2C_Stop();                     // 发送停止信号
  return 0;
}
