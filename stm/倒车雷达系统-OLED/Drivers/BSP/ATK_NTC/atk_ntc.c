#include "./BSP/ATK_NTC/atk_ntc.h"
#include "math.h"

/*  B = 3950，25℃ 标称 10K，上拉 10K，VREF 3.3V
    Rb = Ra / exp(B*(1/Ta-1/Tb)) 的变形求解 Tb
*/
#define NTC_RA      10000.0f
#define NTC_TA      (273.15f + 25.0f)
#define NTC_B       3950.0f
#define NTC_KA      273.15f

/**
 * @brief       由 ADC 值换算摄氏度
 * @param       adc_val : PA2 上读到的 12 位 ADC 值
 * @retval      温度，单位 ℃
 * @note        只用到 AO 一路模拟量，DO 不再使用，
 *              所以这里没有 atk_ntc_init()，也不会去配置 PA3。
 */
float atk_ntc_get_temp(uint16_t adc_val)
{
    float v1, v2, rb, temp;

    if (adc_val == 0)
    {
        return -99.0f;                      /* 开路保护 */
    }

    v1 = (float)adc_val * ADC_3V3 / 4096.0f;      /* 热敏电阻分压 */
    v2 = ADC_3V3 - v1;                            /* 上拉电阻分压 */
    if (v2 <= 0.0f)
    {
        return 150.0f;
    }

    rb   = v1 / (v2 / NTC_RA);                    /* 当前 NTC 阻值 */
    temp = logf(NTC_RA / rb) / NTC_B;
    temp = 1.0f / ((1.0f / NTC_TA) - temp);
    temp -= NTC_KA;

    if (temp > 150.0f) temp = 150.0f;
    if (temp < -40.0f) temp = -40.0f;

    return temp;
}
