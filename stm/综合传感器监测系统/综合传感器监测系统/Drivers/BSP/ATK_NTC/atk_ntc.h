#ifndef __ATK_NTC_H
#define __ATK_NTC_H

#include "./SYSTEM/sys/sys.h"
#include "./BSP/ADC/adc.h"

/* NTC 热敏电阻：AO -> PA2 (ADC1_IN2)，DO -> PA3 */
#define ATK_NTC_DO_GPIO_PORT          GPIOA
#define ATK_NTC_DO_GPIO_PIN           GPIO_PIN_3
#define ATK_NTC_DO_GPIO_CLK_ENABLE()  do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)

#define ATK_NTC_DO      HAL_GPIO_ReadPin(ATK_NTC_DO_GPIO_PORT, ATK_NTC_DO_GPIO_PIN)

void  atk_ntc_init(void);                  /* 仅初始化 DO 引脚，ADC 由 app 统一初始化 */
float atk_ntc_get_temp(uint16_t adc_val);  /* 由 ADC 值换算摄氏度 */

#endif
