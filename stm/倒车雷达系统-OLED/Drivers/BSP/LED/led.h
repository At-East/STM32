#ifndef __LED_H
#define __LED_H

#include "./SYSTEM/sys/sys.h"

/******************************************************************************************/
/* 本工程只保留一个状态灯：
 *
 *   LED0   状态灯   PA12
 *
 * 原综合传感器工程里的板载流水灯 LED1~LED8（PB8~PB15）已经从驱动里去掉：
 *   - PB8 / PB9 让给双灯泡报警器（atk_warnlight）
 *   - PB10~PB15 不再被占用，可以留给其它用途
 */
/******************************************************************************************/

#define LED0_GPIO_PORT          GPIOA
#define LED0_GPIO_PIN           GPIO_PIN_12
#define LED0_GPIO_CLK_ENABLE()  do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)

#define LED0(x)        do{ x ? HAL_GPIO_WritePin(LED0_GPIO_PORT, LED0_GPIO_PIN, GPIO_PIN_RESET) : \
                               HAL_GPIO_WritePin(LED0_GPIO_PORT, LED0_GPIO_PIN, GPIO_PIN_SET); }while(0)
#define LED0_TOGGLE()  do{ HAL_GPIO_TogglePin(LED0_GPIO_PORT, LED0_GPIO_PIN); }while(0)

void led_init(void);

#endif
