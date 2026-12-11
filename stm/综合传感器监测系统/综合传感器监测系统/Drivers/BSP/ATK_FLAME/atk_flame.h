#ifndef __ATK_FLAME_H
#define __ATK_FLAME_H

#include "./SYSTEM/sys/sys.h"

/******************************************************************************************/
/* 火焰传感器：DO -> PB7
 *
 *  模块上一般有 4 个脚：VCC / GND / DO / AO
 *  本程序只用 DO（数字量输出），模块上的电位器可以调检测灵敏度
 *
 *  本程序按实测模块设置：检测到火焰时 DO 输出高电平
 *  如果你的模块正好相反（检测到火焰输出低电平），把 ATK_FLAME_ACTIVE_LEVEL 改成 0
 */
#define ATK_FLAME_DO_GPIO_PORT          GPIOB
#define ATK_FLAME_DO_GPIO_PIN           GPIO_PIN_7
#define ATK_FLAME_DO_GPIO_CLK_ENABLE()  do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)

#define ATK_FLAME_ACTIVE_LEVEL          1       /* 0：有火时 DO = 低电平；1：有火时 DO = 高电平 */

#define ATK_FLAME_DO    HAL_GPIO_ReadPin(ATK_FLAME_DO_GPIO_PORT, ATK_FLAME_DO_GPIO_PIN)

void    atk_flame_init(void);
uint8_t atk_flame_detected(void);   /* 1 = 检测到火焰，0 = 没有火焰 */

#endif
