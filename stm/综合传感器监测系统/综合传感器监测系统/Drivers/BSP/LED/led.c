#include "./BSP/LED/led.h"

/* 流水灯位图 -> 引脚映射表 */
static const uint16_t g_ledf_pin[LED_FLOW_NUM] = {
    GPIO_PIN_8,  GPIO_PIN_9,  GPIO_PIN_10, GPIO_PIN_11,
    GPIO_PIN_12, GPIO_PIN_13, GPIO_PIN_14, GPIO_PIN_15
};

void led_init(void)
{
    GPIO_InitTypeDef gpio_init_struct = {0};

    LED0_GPIO_CLK_ENABLE();
    LEDF_GPIO_CLK_ENABLE();

    gpio_init_struct.Pin   = LED0_GPIO_PIN;
    gpio_init_struct.Mode  = GPIO_MODE_OUTPUT_PP;
    gpio_init_struct.Pull  = GPIO_PULLUP;
    gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(LED0_GPIO_PORT, &gpio_init_struct);

    gpio_init_struct.Pin   = LEDF_ALL_PIN;
    gpio_init_struct.Mode  = GPIO_MODE_OUTPUT_PP;
    gpio_init_struct.Pull  = GPIO_PULLUP;
    gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(LEDF_GPIO_PORT, &gpio_init_struct);

    LED0(0);                 /* 状态灯先点亮，表示上电 */
    led_flow_all_off();
}

void led_flow_all_off(void)
{
    HAL_GPIO_WritePin(LEDF_GPIO_PORT, LEDF_ALL_PIN, GPIO_PIN_SET);
}

void led_flow_all_on(void)
{
    HAL_GPIO_WritePin(LEDF_GPIO_PORT, LEDF_ALL_PIN, GPIO_PIN_RESET);
}

void led_flow_one(uint8_t idx)
{
    led_flow_all_off();
    if (idx < LED_FLOW_NUM)
    {
        HAL_GPIO_WritePin(LEDF_GPIO_PORT, g_ledf_pin[idx], GPIO_PIN_RESET);
    }
}

void led_flow_mask(uint8_t mask)
{
    uint8_t i;
    for (i = 0; i < LED_FLOW_NUM; i++)
    {
        HAL_GPIO_WritePin(LEDF_GPIO_PORT, g_ledf_pin[i], (mask & (1 << i)) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    }
}
