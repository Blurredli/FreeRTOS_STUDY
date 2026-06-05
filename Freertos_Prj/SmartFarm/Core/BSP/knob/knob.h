/**
 * @file    knob.h
 * @brief   旋转编码器（旋钮）驱动头文件
 * @note    使用TIM1编码器模式检测旋转方向
 *          支持三种状态：未旋转、左旋、右旋
 *          采用相对位置检测，每次调用重置计数器
 */

#ifndef SMARTFARM_KNOB_H
#define SMARTFARM_KNOB_H

#include "main.h"

/**
 * @brief  旋转方向枚举
 */
typedef enum {
    KNOB_DIR_NONE = 0,   // 未旋转
    KNOB_DIR_LEFT = 1,   // 左旋（逆时针）
    KNOB_DIR_RIGHT = 2,  // 右旋（顺时针）
} KnobDirection;

/**
 * @brief  初始化旋转编码器
 * @note   启动TIM1编码器模式，设置初始计数器值为中间值
 * @param  无
 * @retval 无
 * @usage  在系统初始化后调用：Knob_Init();
 */
void Knob_Init();

/**
 * @brief  检测旋钮是否正在旋转
 * @note   通过比较当前计数器值与初始值判断旋转方向
 *         每次调用后重置计数器为初始值
 *         需要周期性调用以检测旋转事件
 * @param  无
 * @retval KnobDirection: 旋转方向
 *         - KNOB_DIR_NONE: 未旋转
 *         - KNOB_DIR_LEFT: 左旋
 *         - KNOB_DIR_RIGHT: 右旋
 * @usage  在任务循环中调用：
 *         while (1) {
 *           KnobDirection dir = Knob_IsRotating();
 *           if (dir == KNOB_DIR_LEFT) {
 *             // 处理左旋事件
 *           } else if (dir == KNOB_DIR_RIGHT) {
 *             // 处理右旋事件
 *           }
 *           osDelay(10);
 *         }
 */
KnobDirection Knob_IsRotating();

#endif //SMARTFARM_KNOB_H

