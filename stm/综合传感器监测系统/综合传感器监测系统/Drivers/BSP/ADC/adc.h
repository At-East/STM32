#ifndef __ADC_H
#define __ADC_H

#include "./SYSTEM/sys/sys.h"

/******************************************************************************************/
/* 三路模拟量统一挂在 ADC1 上，各自使用独立通道
 *  NTC  热敏    PA2  ADC1_IN2
 *  光敏         PA4  ADC1_IN4
 *  烟雾 MQ2     PA5  ADC1_IN5
 */
#define ADC_ADCX                        ADC1
#define ADC_ADCX_CLK_ENABLE()           do{ __HAL_RCC_ADC1_CLK_ENABLE(); }while(0)

#define ADC_NTC_GPIO_PORT               GPIOA
#define ADC_NTC_GPIO_PIN                GPIO_PIN_2
#define ADC_NTC_CH                      ADC_CHANNEL_2

#define ADC_LIGHT_GPIO_PORT             GPIOA
#define ADC_LIGHT_GPIO_PIN              GPIO_PIN_4
#define ADC_LIGHT_CH                    ADC_CHANNEL_4

#define ADC_SMOKE_GPIO_PORT             GPIOA
#define ADC_SMOKE_GPIO_PIN              GPIO_PIN_5
#define ADC_SMOKE_CH                    ADC_CHANNEL_5

#define ADC_GPIO_CLK_ENABLE()           do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)
#define ADC_3V3                         3.3f

void     adc_init(void);
uint16_t adc_read(uint32_t ch);
uint16_t adc_read_avg(uint32_t ch, uint8_t times);

#endif
