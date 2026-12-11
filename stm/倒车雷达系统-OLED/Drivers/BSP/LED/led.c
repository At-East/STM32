#include "./BSP/LED/led.h"

/**
 * @brief       初始化状态灯 LED0(PA12)
 * @param       无
 * @retval      无
 * @note        不再初始化 PB8~PB15，那两个脚归双灯泡报警器用。
 */
void led_init(void)
{
    GPIO_InitTypeDef gpio_init_struct = {0};

    LED0_GPIO_CLK_ENABLE();

    gpio_init_struct.Pin   = LED0_GPIO_PIN;
    gpio_init_struct.Mode  = GPIO_MODE_OUTPUT_PP;
    gpio_init_struct.Pull  = GPIO_PULLUP;
    gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(LED0_GPIO_PORT, &gpio_init_struct);

    LED0(0);                 /* 状态灯点亮，表示程序已运行 */
}
