#include "./BSP/ATK_LIGHT/atk_light.h"

void atk_light_init(void)
{
    GPIO_InitTypeDef gpio_init_struct = {0};

    ATK_LIGHT_DO_GPIO_CLK_ENABLE();
    gpio_init_struct.Pin  = ATK_LIGHT_DO_GPIO_PIN;
    gpio_init_struct.Mode = GPIO_MODE_INPUT;
    gpio_init_struct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(ATK_LIGHT_DO_GPIO_PORT, &gpio_init_struct);
}

/* 原始模块：adc/40 得 0~100 的倒数，再取反成"亮度" */
uint8_t atk_light_get_val(uint16_t adc_val)
{
    uint32_t v = adc_val / 40;

    if (v > 100)
    {
        v = 100;
    }
    return (uint8_t)(100 - v);
}
