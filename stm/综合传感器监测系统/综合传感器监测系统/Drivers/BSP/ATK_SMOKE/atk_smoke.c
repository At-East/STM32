#include "./BSP/ATK_SMOKE/atk_smoke.h"
#include "math.h"

void atk_smoke_init(void)
{
    GPIO_InitTypeDef gpio_init_struct = {0};

    ATK_SMOKE_DO_GPIO_CLK_ENABLE();
    gpio_init_struct.Pin  = ATK_SMOKE_DO_GPIO_PIN;
    gpio_init_struct.Mode = GPIO_MODE_INPUT;
    gpio_init_struct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(ATK_SMOKE_DO_GPIO_PORT, &gpio_init_struct);
}

float atk_smoke_get_voltage(uint16_t adc_val)
{
    return (float)adc_val * ADC_3V3 / 4096.0f;
}

float atk_smoke_get_ppm(uint16_t adc_val)
{
    float vrl, rs, rs0;

    vrl = atk_smoke_get_voltage(adc_val);
    if (vrl < 0.01f)
    {
        vrl = 0.01f;                        /* ·ÀÖ¹³ýÁã */
    }

    rs  = (SMOKE_VC - vrl) * SMOKE_RL / vrl;    /* ´«¸ÐÆ÷ÄÚ×è */
    rs0 = rs / SMOKE_R0;

    if (rs0 <= 0.0f)
    {
        return 0.0f;
    }
    return SMOKE_A * powf(rs0, SMOKE_B);
}
