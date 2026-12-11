/**
 ****************************************************************************************************
 * @file        atk_ultrasonic.h
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.0
 * @date        2024-11-01
 * @brief       超声波测距模块驱动代码
 * @license     Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 * @attention
 * 
 * 实验平台:正点原子 F103开发板
 * 在线视频:www.yuanzige.com
 * 技术论坛:www.openedv.com
 * 公司网址:www.alientek.com
 * 购买地址:openedv.taobao.com
 *
 * 修改说明
 * V1.0 20241101
 * 第一次发布
 * 
 ****************************************************************************************************
 */

#ifndef __ULTRASONIC_H
#define __ULTRASONIC_H

#include "./SYSTEM/sys/sys.h"

/******************************************************************************************/
/* 引脚定义 */
#define TRIG_GPIO_PORT          GPIOA
#define TRIG_GPIO_PIN           GPIO_PIN_2
#define TRIG_GPIO_CLK_ENABLE()  do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)     /* PA口时钟使能 */

/******************************************************************************************/
/* IO操作 */
#define TRIG(x)                 do { (x) ?                                                  \
                                    HAL_GPIO_WritePin(TRIG_GPIO_PORT, TRIG_GPIO_PIN, GPIO_PIN_SET):     \
                                    HAL_GPIO_WritePin(TRIG_GPIO_PORT, TRIG_GPIO_PIN, GPIO_PIN_RESET);   \
                                } while (0)

/******************************************************************************************/
/* 函数声明 */
void atk_ultrasonic_init(void);     /* 超声波模块初始化函数 */
float atk_ultrasonic_distance(uint32_t high_timer);
void atk_ultrasonic_start(void);
#endif
