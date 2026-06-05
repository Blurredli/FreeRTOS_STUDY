/**
 * @file    soil_moisture.c
 * @brief   土壤湿度传感器驱动实现
 * @note    使用ADC采集土壤湿度传感器的模拟量
 *          传感器原理：土壤湿度增加导致电阻减小，电压变化
 *          ADC配置：12位精度，参考电压3.3V
 *          数据处理：
 *          - ADC范围：0-4095（12位）
 *          - 限制最大值：4000
 *          - 转换为0-100的相对值
 *          应用场景：
 *          - 自动灌溉系统
 *          - 土壤监测
 *          - 智能农业
 */

#include "soil_moisture.h"
#include "adc.h"

/**
 * @brief  初始化土壤湿度传感器
 * @note   启动ADC2，开始模拟量采集
 *         需要在系统初始化后调用
 *         ADC配置已在CubeMX中完成
 */
void SoilMoisture_init(void) {
  HAL_ADC_Start(&hadc2);  // 启动ADC2
}

/**
 * @brief  获取土壤湿度值
 * @note   读取ADC值并转换为土壤湿度（0-100）
 *         计算原理：
 *         1. 读取ADC原始值（0-4095）
 *         2. 限制最大值为4000（防止溢出）
 *         3. 转换公式：湿度值 = 100 - ADC值/40
 *         4. 结果范围：0-100
 *         传感器特性：
 *         - 干燥时：传感器电阻大，ADC值高（约4000），湿度值接近0
 *         - 湿润时：传感器电阻小，ADC值低，湿度值增大
 *         - 非常湿润时：传感器电阻很小，ADC值很低，湿度值接近100
 *         注意：此值仅为相对值，无法精确表示土壤湿度百分比
 *         建议：使用前需要根据实际土壤环境进行校准
 * @param  无
 * @retval 土壤湿度值（0-100）
 *         - 0：干燥
 *         - 50：适中
 *         - 100：湿润
 * @usage  在任务中周期性调用：
 *         while (1) {
 *           uint16_t humidity = SoilMoisture_Get();
 *           if (humidity < 30) {
 *             // 土壤干燥，启动水泵灌溉
 *             Pump_On();
 *             osDelay(5000);
 *             Pump_Off();
 *           }
 *           osDelay(1000);
 *         }
 */
uint16_t SoilMoisture_Get() {
  uint16_t adc = HAL_ADC_GetValue(&hadc2);  // 读取ADC值
  if (adc > 4000) {
    adc = 4000;  // 限制最大值，防止计算溢出
  }
  return 100 - adc / 40;  // 转换为0-100的相对值
}
