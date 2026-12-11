#include "./BSP/ATK_NTC/atk_ntc.h"
#include "math.h"

/*  B = 3950，25℃ 标称 10K，上拉 10K，VREF 3.3V
    Rb = Ra / exp(B*(1/Ta-1/Tb)) 的变形求解 Tb
*/
#define NTC_RA      10000.0f
#define NTC_TA      (273.15f + 25.0f)
#define NTC_B       3950.0f
#define NTC_KA      273.15f

void atk_ntc_init(void)
{
    GPIO_InitTypeDef gpio_init_struct = {0};

    ATK_NTC_DO_GPIO_CLK_ENABLE();
    gpio_init_struct.Pin  = ATK_NTC_DO_GPIO_PIN;
    gpio_init_struct.Mode = GPIO_MODE_INPUT;
    gpio_init_struct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(ATK_NTC_DO_GPIO_PORT, &gpio_init_struct);
}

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
