#ifndef __ATK_SMOKE_H
#define __ATK_SMOKE_H

#include "./SYSTEM/sys/sys.h"
#include "./BSP/ADC/adc.h"

/* 烟雾传感器 MQ2：AO -> PA5 (ADC1_IN5)，DO -> PA7 */
#define ATK_SMOKE_DO_GPIO_PORT          GPIOA
#define ATK_SMOKE_DO_GPIO_PIN           GPIO_PIN_7
#define ATK_SMOKE_DO_GPIO_CLK_ENABLE()  do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)

#define ATK_SMOKE_DO    HAL_GPIO_ReadPin(ATK_SMOKE_DO_GPIO_PORT, ATK_SMOKE_DO_GPIO_PIN)

/* MQ2 拟合参数 */
#define SMOKE_RL      10.0f      /* 模块上负载电阻 RL = 10k */
#define SMOKE_R0      14.0f      /* 洁净空气中传感器阻值，可按实测标定 */
#define SMOKE_VC      5.0f       /* MQ2 供电电压 */
#define SMOKE_A       45.852f
#define SMOKE_B      (-1.649f)

void  atk_smoke_init(void);
float atk_smoke_get_voltage(uint16_t adc_val);
float atk_smoke_get_ppm(uint16_t adc_val);

#endif
