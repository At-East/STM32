#ifndef __LED_H
#define __LED_H

#include "./SYSTEM/sys/sys.h"

/******************************************************************************************/
/* 引脚定义
 *  LED0      状态灯      PA12
 *  LED1~LED8 流水灯      PB8 ~ PB15
 *  均为低电平点亮
 */
#define LED0_GPIO_PORT          GPIOA
#define LED0_GPIO_PIN           GPIO_PIN_12
#define LED0_GPIO_CLK_ENABLE()  do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)

#define LEDF_GPIO_PORT          GPIOB
#define LEDF_GPIO_CLK_ENABLE()  do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)
#define LEDF_ALL_PIN            (GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_11| \
                                 GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15)

#define LED_FLOW_NUM            8

/* 状态灯操作 */
#define LED0(x)        do{ x ? HAL_GPIO_WritePin(LED0_GPIO_PORT, LED0_GPIO_PIN, GPIO_PIN_RESET) : \
                               HAL_GPIO_WritePin(LED0_GPIO_PORT, LED0_GPIO_PIN, GPIO_PIN_SET); }while(0)
#define LED0_TOGGLE()  do{ HAL_GPIO_TogglePin(LED0_GPIO_PORT, LED0_GPIO_PIN); }while(0)

void led_init(void);
void led_flow_all_off(void);
void led_flow_all_on(void);
void led_flow_one(uint8_t idx);
void led_flow_mask(uint8_t mask);

#endif
