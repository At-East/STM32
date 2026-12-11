/**
 ****************************************************************************************************
 * @file        demo.c
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.0
 * @date        2024-11-01
 * @brief       倒车雷达系统 测试代码
 * @license     Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 * @attention
 *
 * 实验平台:正点原子 M48Z-M3最小系统板STM32F103版
 * 在线视频:www.yuanzige.com
 * 技术论坛:www.openedv.com
 * 公司网址:www.alientek.com
 * 购买地址:openedv.taobao.com
 *
 ****************************************************************************************************
 */

#include "demo.h"
#include "./BSP/ATK_ULTRASONIC/atk_ultrasonic.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/LED/led.h"
#include "./BSP/KEY/key.h"
#include "./BSP/TIM/gtim.h"
#include "./BSP/ATK_BUZZER/atk_buzzer.h"


extern uint8_t  g_timxchy_cap_sta;                      /* 输入捕获状态 */
extern uint16_t g_timxchy_cap_val;                      /* 输入捕获值 */

/**
 * @brief       例程演示入口函数
 * @param       无
 * @retval      无
 */
void demo_run(void)
{
    uint32_t temp = 0;

    atk_ultrasonic_init();                              /* 初始化超声波测距模块 */
    atk_buzzer_init();                                  /* 初始化蜂鸣器模块 */
    
    while (1)
    {
        atk_ultrasonic_start();
        
        if (g_timxchy_cap_sta & 0X80)                   /* 成功捕获到了一次高电平 */
        {
            temp = g_timxchy_cap_sta & 0X3F;
            temp *= 0xFFFF;                             /* 溢出时间总和 */
            temp += g_timxchy_cap_val;                  /* 得到总的高电平时间 */
            g_timxchy_cap_sta = 0;                      /* 开启下一次捕获 */

            if(atk_ultrasonic_distance(temp) < 5)       /* 超声波测距检测到距离小于5cm */
            {
                ATK_BUZZER_TOGGLE();                    /* 蜂鸣器报警 */
            }
            else                                        /* 超声波测距检测到距离大于等于5cm */
            {
                ATK_BUZZER(0);                          /* 蜂鸣器关闭 */
            }
        }

        delay_ms(100);
    }
}


