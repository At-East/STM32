#include "./BSP/ATK_FAN/atk_fan.h"
#include "./BSP/TIM/atim.h"

#define FAN_ARR     50
#define FAN_PSC     72

void atk_fan_init(void)
{
    atim_pwm_init(FAN_ARR - 1, FAN_PSC - 1);     /* 1MHz ¼ÆÊý, 20kHz PWM */
    atk_fan_stop();
}

void atk_fan_set(uint8_t percent)
{
    uint16_t ccr;

    if (percent > 100)
    {
        percent = 100;
    }
    ccr = (uint16_t)((uint32_t)percent * FAN_ARR / 100);
    atim_pwm_set(ccr);
}

void atk_fan_stop(void)
{
    atim_pwm_set(0);
}

void atk_fan_dir(uint8_t rev)
{
    HAL_GPIO_WritePin(FAN_DIR_GPIO_PORT, FAN_DIR_GPIO_PIN, rev ? GPIO_PIN_SET : GPIO_PIN_RESET);
}
