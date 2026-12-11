#include "./BSP/KEY/key.h"
#include "./SYSTEM/delay/delay.h"

void key_init(void)
{
    GPIO_InitTypeDef gpio_init_struct = {0};

    KEY_ONBOARD_GPIO_CLK_ENABLE();
    KEY0_GPIO_CLK_ENABLE();
    KEY1_GPIO_CLK_ENABLE();

    /* 板载 KEY0（PC13）：按下为高电平，所以用下拉输入 */
    gpio_init_struct.Pin   = KEY_ONBOARD_GPIO_PIN;
    gpio_init_struct.Mode  = GPIO_MODE_INPUT;
    gpio_init_struct.Pull  = GPIO_PULLDOWN;
    gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(KEY_ONBOARD_GPIO_PORT, &gpio_init_struct);

    /* 外接 KEY0 / KEY1：上拉输入，按键另一端接 GND，按下为低电平 */
    gpio_init_struct.Pin   = KEY0_GPIO_PIN;
    gpio_init_struct.Pull  = GPIO_PULLUP;
    HAL_GPIO_Init(KEY0_GPIO_PORT, &gpio_init_struct);

    gpio_init_struct.Pin   = KEY1_GPIO_PIN;
    gpio_init_struct.Pull  = GPIO_PULLUP;
    HAL_GPIO_Init(KEY1_GPIO_PORT, &gpio_init_struct);
}

uint8_t key_scan(uint8_t mode)
{
    static uint8_t key_up = 1;          /* 按键松开标志 */
    uint8_t key_val = 0;

    if (mode == 1)
    {
        key_up = 1;                     /* 支持连按 */
    }

    /* 任意一个键按下：板载键为高，外接键为低 */
    if ((key_up == 1) && ((KEY_ONBOARD == 1) || (KEY0 == 0) || (KEY1 == 0)))
    {
        key_up = 0;
        delay_ms(10);                   /* 去抖 */

        if (KEY_ONBOARD == 1)
        {
            key_val = KEY_ONBOARD_PRES;
        }
        if (KEY0 == 0)
        {
            key_val = KEY0_PRES;
        }
        if (KEY1 == 0)
        {
            key_val = KEY1_PRES;
        }
    }
    else if ((KEY_ONBOARD == 0) && (KEY0 == 1) && (KEY1 == 1))   /* 全部松开 */
    {
        key_up = 1;
    }

    return key_val;
}
