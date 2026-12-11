#ifndef __ADC_H
#define __ADC_H

#include "./SYSTEM/sys/sys.h"

/******************************************************************************************/
/* 本工程只有一路模拟量：NTC 热敏电阻
 *
 *  热敏 AO   PA2   ADC1_IN2
 *
 * 原综合传感器工程把三路传感器挂在同一个 ADC1 上（PA2/PA4/PA5），
 * 本工程用不到另外两路，已经去掉，PA4 / PA5 不再被配置成模拟口。
 */
/******************************************************************************************/

#define ADC_ADCX                        ADC1
#define ADC_ADCX_CLK_ENABLE()           do{ __HAL_RCC_ADC1_CLK_ENABLE(); }while(0)

#define ADC_NTC_GPIO_PORT               GPIOA
#define ADC_NTC_GPIO_PIN                GPIO_PIN_2
#define ADC_NTC_CH                      ADC_CHANNEL_2

#define ADC_GPIO_CLK_ENABLE()           do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)
#define ADC_3V3                         3.3f

void     adc_init(void);
uint16_t adc_read(uint32_t ch);
uint16_t adc_read_avg(uint32_t ch, uint8_t times);

#endif
