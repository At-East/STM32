#include "./BSP/ATK_FLAME/atk_flame.h"

void atk_flame_init(void)
{
    GPIO_InitTypeDef gpio_init_struct = {0};

    ATK_FLAME_DO_GPIO_CLK_ENABLE();

    gpio_init_struct.Pin  = ATK_FLAME_DO_GPIO_PIN;
    gpio_init_struct.Mode = GPIO_MODE_INPUT;
#if (ATK_FLAME_ACTIVE_LEVEL == 0)
    gpio_init_struct.Pull = GPIO_PULLUP;        /* 低电平有效：上拉，传感器没接好也不会误报 */
#else
    gpio_init_struct.Pull = GPIO_PULLDOWN;      /* 高电平有效：下拉，传感器没接好也不会误报 */
#endif
    HAL_GPIO_Init(ATK_FLAME_DO_GPIO_PORT, &gpio_init_struct);
}

/* 读 DO 引脚：等于有效电平就认为检测到火焰 */
uint8_t atk_flame_detected(void)
{
    if (ATK_FLAME_DO == ATK_FLAME_ACTIVE_LEVEL)
    {
        return 1;
    }
    return 0;
}
