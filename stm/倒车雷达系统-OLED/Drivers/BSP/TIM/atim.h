#ifndef __ATIM_H
#define __ATIM_H

#include "./SYSTEM/sys/sys.h"

/******************************************************************************************/
/* 风扇 PWM：TIM3_CH3 -> PB0
 *   72MHz / 72 = 1MHz 计数，/ 50 = 20kHz PWM
 * 风扇方向控制脚：PB1（低电平 = 正转，默认）
 */
#define FAN_PWM_TIM                 TIM3
#define FAN_PWM_TIM_CLK_ENABLE()    do{ __HAL_RCC_TIM3_CLK_ENABLE(); }while(0)
#define FAN_PWM_CH                  TIM_CHANNEL_3

#define FAN_PWM_GPIO_PORT           GPIOB
#define FAN_PWM_GPIO_PIN            GPIO_PIN_0
#define FAN_PWM_GPIO_CLK_ENABLE()   do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)

#define FAN_DIR_GPIO_PORT           GPIOB
#define FAN_DIR_GPIO_PIN            GPIO_PIN_1

extern TIM_HandleTypeDef g_fan_pwm_handle;

void atim_pwm_init(uint16_t arr, uint16_t psc);
void atim_pwm_set(uint16_t ccr);
uint16_t atim_pwm_get_arr(void);

#endif
