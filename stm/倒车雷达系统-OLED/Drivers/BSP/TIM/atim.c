#include "./BSP/TIM/atim.h"

TIM_HandleTypeDef g_fan_pwm_handle;

void atim_pwm_init(uint16_t arr, uint16_t psc)
{
    GPIO_InitTypeDef gpio_init_struct = {0};
    TIM_OC_InitTypeDef tim_oc_struct = {0};

    FAN_PWM_TIM_CLK_ENABLE();
    FAN_PWM_GPIO_CLK_ENABLE();

    /* PWM 输出脚 PB0 */
    gpio_init_struct.Pin   = FAN_PWM_GPIO_PIN;
    gpio_init_struct.Mode  = GPIO_MODE_AF_PP;
    gpio_init_struct.Pull  = GPIO_PULLDOWN;
    gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(FAN_PWM_GPIO_PORT, &gpio_init_struct);

    /* 方向脚 PB1：推挽输出，默认低电平（正转） */
    gpio_init_struct.Pin   = FAN_DIR_GPIO_PIN;
    gpio_init_struct.Mode  = GPIO_MODE_OUTPUT_PP;
    gpio_init_struct.Pull  = GPIO_PULLDOWN;
    gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(FAN_DIR_GPIO_PORT, &gpio_init_struct);
    HAL_GPIO_WritePin(FAN_DIR_GPIO_PORT, FAN_DIR_GPIO_PIN, GPIO_PIN_RESET);

    g_fan_pwm_handle.Instance               = FAN_PWM_TIM;
    g_fan_pwm_handle.Init.Prescaler         = psc;
    g_fan_pwm_handle.Init.CounterMode       = TIM_COUNTERMODE_UP;
    g_fan_pwm_handle.Init.Period            = arr;
    g_fan_pwm_handle.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;
    g_fan_pwm_handle.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    HAL_TIM_PWM_Init(&g_fan_pwm_handle);

    tim_oc_struct.OCMode     = TIM_OCMODE_PWM1;
    tim_oc_struct.OCPolarity = TIM_OCPOLARITY_HIGH;
    tim_oc_struct.Pulse      = 0;
    HAL_TIM_PWM_ConfigChannel(&g_fan_pwm_handle, &tim_oc_struct, FAN_PWM_CH);

    HAL_TIM_PWM_Start(&g_fan_pwm_handle, FAN_PWM_CH);
}

void atim_pwm_set(uint16_t ccr)
{
    uint16_t arr = __HAL_TIM_GetAutoreload(&g_fan_pwm_handle);

    if (ccr > arr)
    {
        ccr = arr;
    }
    __HAL_TIM_SetCompare(&g_fan_pwm_handle, FAN_PWM_CH, ccr);
}

uint16_t atim_pwm_get_arr(void)
{
    return (uint16_t)__HAL_TIM_GetAutoreload(&g_fan_pwm_handle);
}
