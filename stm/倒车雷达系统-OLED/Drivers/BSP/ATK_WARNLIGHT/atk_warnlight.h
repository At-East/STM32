/**
 ****************************************************************************************************
 * @file        atk_warnlight.h
 * @version     V1.0
 * @date        2026-12-11
 * @brief       双灯泡报警装置驱动
 *
 *  两个小灯泡交替闪烁，用于倒车雷达的距离报警。
 *  默认接板载 LED1 / LED2（PB8 / PB9），低电平点亮。
 *  如果要接外部灯泡（三极管 / 继电器驱动），
 *  把 WARNLIGHT_ACTIVE_LOW 改成 0，并把引脚改成实际使用的脚。
 ****************************************************************************************************
 */

#ifndef __ATK_WARNLIGHT_H
#define __ATK_WARNLIGHT_H

#include "./SYSTEM/sys/sys.h"

/******************************************************************************************/
/* 引脚定义：两个灯泡挂同一个 GPIOB，方便一次写两个脚 */
#define WARNLIGHT_GPIO_PORT             GPIOB
#define WARNLIGHT_GPIO_CLK_ENABLE()     do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)

#define WARNLIGHT1_GPIO_PIN             GPIO_PIN_8      /* 灯泡1 */
#define WARNLIGHT2_GPIO_PIN             GPIO_PIN_9      /* 灯泡2 */

/* 1 = 低电平点亮（板载 LED，默认）   0 = 高电平点亮（外部高有效电路） */
#define WARNLIGHT_ACTIVE_LOW            1

/******************************************************************************************/
/* 函数声明 */
void atk_warnlight_init(void);                  /* 初始化两个灯泡的 IO */
void atk_warnlight_off(void);                   /* 两个灯泡全灭 */
void atk_warnlight_both(uint8_t on);            /* 两个灯泡同时亮 / 同时灭 */
void atk_warnlight_one(uint8_t idx);            /* idx = 0 只亮灯泡1，idx = 1 只亮灯泡2 */

#endif
