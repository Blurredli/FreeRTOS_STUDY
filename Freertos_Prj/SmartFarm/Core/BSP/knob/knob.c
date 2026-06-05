/**
 * @file    knob.c
 * @brief   旋转编码器（旋钮）驱动实现
 * @note    使用TIM1编码器模式检测旋转方向
 *          编码器模式：TIM1编码器接口模式3（双沿计数）
 *          计数器：16位，初始值为32767（中间值）
 *          检测原理：通过比较当前计数器值与初始值判断旋转方向
 *          硬件连接：
 *          - 旋钮A相：TIM1_CH1 (PA8)
 *          - 旋钮B相：TIM1_CH2 (PA9)
 */

#include "knob.h"
#include "stm32f1xx_hal_tim.h"
#include "tim.h"

#define COUNTER_INIT_VALUE (65535/2)  // 计数器初始值，16位计数器的一半

/**
 * @brief  设置TIM1计数器值
 * @param  count: 要设置的计数值
 * @note   使用HAL库宏直接操作定时器寄存器
 */
void Knot_SetCounter(uint32_t count) {
    __HAL_TIM_SET_COUNTER(&htim1, count);
}

/**
 * @brief  获取TIM1计数器当前值
 * @note   使用HAL库宏直接读取定时器寄存器
 * @retval 当前计数值
 */
uint32_t Knob_GetCounter() {
    return __HAL_TIM_GET_COUNTER(&htim1);
}

/**
 * @brief  初始化旋转编码器
 * @note   初始化流程：
 *         1. 启动TIM1编码器模式，使用所有通道
 *         2. 设置计数器初始值为中间值（32767）
 *         编码器模式配置：
 *         - 模式3：双沿计数（A相和B相的上升沿和下降沿都计数）
 *         - 分频：无分频
 *         - 计数方向：向上计数
 */
void Knob_Init() {
    HAL_TIM_Encoder_Start(&htim1, TIM_CHANNEL_ALL);  // 启动编码器模式
    Knot_SetCounter(COUNTER_INIT_VALUE);  // 设置初始值
}

/**
 * @brief  检测旋钮是否正在旋转
 * @note   检测原理：
 *         1. 读取当前计数器值
 *         2. 与初始值比较判断旋转方向
 *         3. 重置计数器为初始值
 *         状态判断：
 *         - 计数器 > 初始值：右旋（顺时针）
 *         - 计数器 < 初始值：左旋（逆时针）
 *         - 计数器 = 初始值：未旋转
 *         注意：每次调用后计数器会重置，因此只能检测单次旋转事件
 * @param  无
 * @retval KnobDirection: 旋转方向
 * @usage  在任务循环中周期性调用，建议调用间隔10ms
 */
KnobDirection Knob_IsRotating() {
    uint32_t counter = Knob_GetCounter();
    KnobDirection direction = KNOB_DIR_NONE;
    if (counter > COUNTER_INIT_VALUE) {
        direction = KNOB_DIR_RIGHT;  // 右旋（顺时针）
    } else if (counter < COUNTER_INIT_VALUE) {
        direction = KNOB_DIR_LEFT;   // 左旋（逆时针）
    }
    Knot_SetCounter(COUNTER_INIT_VALUE);  // 重置计数器
    return direction;
}

