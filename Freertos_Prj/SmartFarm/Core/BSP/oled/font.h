/**
 * @file    font.h
 * @brief   字体和图像结构体定义
 * @note    支持ASCII字体和中文字体
 *          ASCII字体：8x6, 12x6, 16x8, 24x12
 *          中文字体：12x12, 16x16
 *          字模数据可使用波特律动LED取模工具生成
 *          编码格式：UTF-8
 */

#ifndef __FONT_H
#define __FONT_H
#include "stdint.h"
#include "string.h"

/**
 * @brief  ASCII字体结构体
 * @note   用于存储ASCII字符的字模数据
 *         字符范围：空格(0x20)到~(0x7E)
 *         每个字符占用 w * ((h+7)/8) 字节
 */
typedef struct ASCIIFont {
  uint8_t h;          // 字高度（像素）
  uint8_t w;          // 字宽度（像素）
  uint8_t *chars;     // 字模数据数组
} ASCIIFont;

extern const ASCIIFont afont12x6;  // 12x6 ASCII字体

/**
 * @brief  中文字体结构体
 * @note   用于存储中文字符的字模数据
 *         字库格式：前4字节UTF-8编码 + 字模数据
 *         字模数据使用波特律动LED取模工具生成
 *         支持UTF-8编码的中文显示
 */
typedef struct Font {
  uint8_t h;              // 字高度（像素）
  uint8_t w;              // 字宽度（像素）
  const uint8_t *chars;   // 字库数据（UTF-8编码 + 字模）
  uint8_t len;            // 字库长度（字符数量）
  const ASCIIFont *ascii; // 缺省ASCII字体（当字库中无对应字符时使用）
} Font;

extern const Font font16x16;  // 16x16中文字体
extern const Font font12x12;  // 12x12中文字体


/**
 * @brief  图片结构体
 * @note   用于存储图片的字模数据
 *         图片数据使用波特律动LED取模工具生成
 *         数据格式：列行式排列
 */
typedef struct Image {
  uint8_t w;           // 图片宽度（像素）
  uint8_t h;           // 图片高度（像素）
  const uint8_t *data; // 图片数据
} Image;



#endif // __FONT_H
