/**
 * @file    oled.h
 * @brief   OLED显示屏驱动头文件
 * @note    支持CH1116 OLED驱动芯片，I2C通信
 *          分辨率：128x64像素
 *          显存结构：8页，每页128列，每列8位
 *          支持图形绘制和文字显示
 *          颜色模式：正常（黑底白字）和反色（白底黑字）
 */

#ifndef __OLED_H__
#define __OLED_H__

#include "font.h"
#include "main.h"
#include "string.h"

/**
 * @brief  颜色模式枚举
 */
typedef enum {
  OLED_COLOR_NORMAL = 0, // 正常模式 黑底白字
  OLED_COLOR_REVERSED    // 反色模式 白底黑字
} OLED_ColorMode;

// 初始化和控制函数
void OLED_Init();              // 初始化OLED
void OLED_DisPlay_On();        // 开启显示
void OLED_DisPlay_Off();       // 关闭显示

// 显存操作函数
void OLED_NewFrame();          // 清空显存，开始新一帧
void OLED_ShowFrame();         // 将显存内容显示到屏幕
void OLED_SetPixel(uint8_t x, uint8_t y, OLED_ColorMode color);  // 设置像素点

// 图形绘制函数
void OLED_DrawLine(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2, OLED_ColorMode color);  // 绘制线段
void OLED_DrawRectangle(uint8_t x, uint8_t y, uint8_t w, uint8_t h, OLED_ColorMode color);  // 绘制矩形
void OLED_DrawFilledRectangle(uint8_t x, uint8_t y, uint8_t w, uint8_t h, OLED_ColorMode color);  // 绘制填充矩形
void OLED_DrawTriangle(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2, uint8_t x3, uint8_t y3, OLED_ColorMode color);  // 绘制三角形
void OLED_DrawFilledTriangle(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2, uint8_t x3, uint8_t y3, OLED_ColorMode color);  // 绘制填充三角形
void OLED_DrawCircle(uint8_t x, uint8_t y, uint8_t r, OLED_ColorMode color);  // 绘制圆
void OLED_DrawFilledCircle(uint8_t x, uint8_t y, uint8_t r, OLED_ColorMode color);  // 绘制填充圆
void OLED_DrawEllipse(uint8_t x, uint8_t y, uint8_t a, uint8_t b, OLED_ColorMode color);  // 绘制椭圆
void OLED_DrawImage(uint8_t x, uint8_t y, const Image *img, OLED_ColorMode color);  // 绘制图片

// 文字绘制函数
void OLED_PrintASCIIChar(uint8_t x, uint8_t y, char ch, const ASCIIFont *font, OLED_ColorMode color);  // 绘制ASCII字符
void OLED_PrintASCIIString(uint8_t x, uint8_t y, char *str, const ASCIIFont *font, OLED_ColorMode color);  // 绘制ASCII字符串
void OLED_PrintString(uint8_t x, uint8_t y, char *str, const Font *font, OLED_ColorMode color);  // 绘制字符串（支持中文）

#endif // __OLED_H__