/**
 ****************************************************************************************************
 * @file        atk_warnlight.c
 * @version     V1.0
 * @date        2026-12-11
 * @brief       双灯泡报警装置驱动
 ****************************************************************************************************
 */

#include "./BSP/ATK_WARNLIGHT/atk_warnlight.h"

/**
 * @brief       按有效电平写一个灯泡
 * @param       pin : 灯泡对应的引脚
 * @param       on  : 1 = 点亮，0 = 熄灭
 * @retval      无
 */
static void warnlight_write(uint16_t pin, uint8_t on)
{
#if WARNLIGHT_ACTIVE_LOW
    HAL_GPIO_WritePin(WARNLIGHT_GPIO_PORT, pin, on ? GPIO_PIN_RESET : GPIO_PIN_SET);
#else
    HAL_GPIO_WritePin(WARNLIGHT_GPIO_PORT, pin, on ? GPIO_PIN_SET : GPIO_PIN_RESET);
#endif
}

/**
 * @brief       初始化两个灯泡的 IO，上电默认全灭
 * @param       无
 * @retval      无
 */
void atk_warnlight_init(void)
{
    GPIO_InitTypeDef gpio_init_struct = {0};

    WARNLIGHT_GPIO_CLK_ENABLE();

    gpio_init_struct.Pin   = WARNLIGHT1_GPIO_PIN | WARNLIGHT2_GPIO_PIN;
    gpio_init_struct.Mode  = GPIO_MODE_OUTPUT_PP;
    gpio_init_struct.Pull  = GPIO_PULLUP;
    gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(WARNLIGHT_GPIO_PORT, &gpio_init_struct);

    atk_warnlight_off();
}

/**
 * @brief       两个灯泡全灭
 * @param       无
 * @retval      无
 */
void atk_warnlight_off(void)
{
    warnlight_write(WARNLIGHT1_GPIO_PIN, 0);
    warnlight_write(WARNLIGHT2_GPIO_PIN, 0);
}

/**
 * @brief       两个灯泡同时亮 / 同时灭
 * @param       on : 1 = 全亮，0 = 全灭
 * @retval      无
 */
void atk_warnlight_both(uint8_t on)
{
    warnlight_write(WARNLIGHT1_GPIO_PIN, on);
    warnlight_write(WARNLIGHT2_GPIO_PIN, on);
}

/**
 * @brief       只亮一个灯泡（另一个同时熄灭），用来做交替闪烁
 * @param       idx : 0 = 亮灯泡1，其它 = 亮灯泡2
 * @retval      无
 */
void atk_warnlight_one(uint8_t idx)
{
    if (idx == 0)
    {
        warnlight_write(WARNLIGHT1_GPIO_PIN, 1);
        warnlight_write(WARNLIGHT2_GPIO_PIN, 0);
    }
    else
    {
        warnlight_write(WARNLIGHT1_GPIO_PIN, 0);
        warnlight_write(WARNLIGHT2_GPIO_PIN, 1);
    }
}
