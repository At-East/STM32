#ifndef __KEY_H
#define __KEY_H

#include "./SYSTEM/sys/sys.h"

/******************************************************************************************/
/* 按键输入（三个键任意按下一个都执行同样的功能）
 *
 *  板载 KEY0   PC13   高电平有效（板子自带按键，和课程其它实验一致，不用接线）
 *  外接 KEY0   PB5    上拉输入，按键另一端接 GND，低电平有效
 *  外接 KEY1   PB6    上拉输入，按键另一端接 GND，低电平有效
 *
 *  如果板载按键的极性不一样，改 key.c 里的上/下拉配置和 0/1 判断即可。
 */
#define KEY_ONBOARD_GPIO_PORT           GPIOC
#define KEY_ONBOARD_GPIO_PIN            GPIO_PIN_13
#define KEY_ONBOARD_GPIO_CLK_ENABLE()   do{ __HAL_RCC_GPIOC_CLK_ENABLE(); }while(0)

#define KEY0_GPIO_PORT          GPIOB
#define KEY0_GPIO_PIN           GPIO_PIN_5
#define KEY0_GPIO_CLK_ENABLE()  do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)

#define KEY1_GPIO_PORT          GPIOB
#define KEY1_GPIO_PIN           GPIO_PIN_6
#define KEY1_GPIO_CLK_ENABLE()  do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)

#define KEY_ONBOARD     HAL_GPIO_ReadPin(KEY_ONBOARD_GPIO_PORT, KEY_ONBOARD_GPIO_PIN)  /* 1 = 按下 */
#define KEY0            HAL_GPIO_ReadPin(KEY0_GPIO_PORT, KEY0_GPIO_PIN)                /* 0 = 按下 */
#define KEY1            HAL_GPIO_ReadPin(KEY1_GPIO_PORT, KEY1_GPIO_PIN)                /* 0 = 按下 */

#define KEY_ONBOARD_PRES    3
#define KEY0_PRES           1
#define KEY1_PRES           2

void    key_init(void);
uint8_t key_scan(uint8_t mode);

#endif
