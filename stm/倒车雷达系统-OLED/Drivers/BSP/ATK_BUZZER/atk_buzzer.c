#include "./BSP/ATK_BUZZER/atk_buzzer.h"

void atk_buzzer_init(void)
{
    GPIO_InitTypeDef gpio_init_struct = {0};

    ATK_BUZZER_GPIO_CLK_ENABLE();

    gpio_init_struct.Pin   = ATK_BUZZER_GPIO_PIN;
    gpio_init_struct.Mode  = GPIO_MODE_OUTPUT_PP;
    gpio_init_struct.Pull  = GPIO_PULLDOWN;
    gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(ATK_BUZZER_GPIO_PORT, &gpio_init_struct);

    ATK_BUZZER(0);
}
