#ifndef __ATK_LIGHT_H
#define __ATK_LIGHT_H

#include "./SYSTEM/sys/sys.h"
#include "./BSP/ADC/adc.h"

/* 光敏传感器：AO -> PA4 (ADC1_IN4)，DO -> PA6 */
#define ATK_LIGHT_DO_GPIO_PORT          GPIOA
#define ATK_LIGHT_DO_GPIO_PIN           GPIO_PIN_6
#define ATK_LIGHT_DO_GPIO_CLK_ENABLE()  do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)

#define ATK_LIGHT_DO    HAL_GPIO_ReadPin(ATK_LIGHT_DO_GPIO_PORT, ATK_LIGHT_DO_GPIO_PIN)

void    atk_light_init(void);
uint8_t atk_light_get_val(uint16_t adc_val);   /* 0 ~ 100，数值越大越亮 */

#endif
