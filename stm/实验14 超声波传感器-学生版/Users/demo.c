/**
 ****************************************************************************************************
 * @file        demo.c
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.0
 * @date        2024-11-01
 * @brief       超声波测距模块 测试代码
 * @license     Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 * @attention
 *
 * 实验平台:正点原子 STM32F103开发板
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


extern uint8_t  g_timxchy_cap_sta;              /* 输入捕获状态 */
extern uint16_t g_timxchy_cap_val;              /* 输入捕获值 */

/**
 * @brief       例程演示入口函数
 * @param       无
 * @retval      无
 */
void demo_run(void)
{
    uint32_t temp = 0;
    uint8_t t = 0;

    atk_ultrasonic_init();                      /* 初始化超声波测距模块 */
		 // 定义蜂鸣器控制相关的变量
    uint16_t buzzer_cnt = 0;       // 计时计数器
    uint8_t buzzer_state = 0;      // 蜂鸣器当前状态 (0: 关, 1: 开)

   
    atk_buzzer_init();
	
	
    while (1)
    {
        atk_ultrasonic_start();
        if (g_timxchy_cap_sta & 0X80)           /* 成功捕获到了一次高电平 */
        {
            temp = g_timxchy_cap_sta & 0X3F;    /* 溢出时间总和 */
            temp *= 0XFFFF;                     /* 得到总的高电平时间 */
            temp += g_timxchy_cap_val;
            g_timxchy_cap_sta = 0;              /* 开启下一次捕获 */

            if (atk_ultrasonic_distance(temp) > 560)
            {
                printf("超过测距范围\r\n");
            }
            else
            {
                printf("测距距离:%.2f cm\r\n", atk_ultrasonic_distance(temp));  /* 测距结果 */
            }
        }
        
        t++;
        if (t > 2)                              /* 200ms进入一次 */
        {
            t = 0;
            LED0_TOGGLE();                      /* LED0闪烁，提示程序运行 */
        }
        delay_ms(100);
    }
	
	
	
	
}


void demo_run(void)
{
    uint32_t temp = 0;
    uint8_t t = 0;

    atk_ultrasonic_init();                      /* 初始化超声波测距模块 */
    
    // 定义蜂鸣器控制相关的变量
    uint16_t buzzer_cnt = 0;       // 计时计数器
    uint8_t buzzer_state = 0;      // 蜂鸣器当前状态 (0: 关, 1: 开)
    
    atk_buzzer_init();                         /* 初始化蜂鸣器 */

    while (1)
    {
        atk_ultrasonic_start();
        if (g_timxchy_cap_sta & 0X80)           /* 成功捕获到了一次高电平 */
        {
            temp = g_timxchy_cap_sta & 0X3F;    /* 溢出时间总和 */
            temp *= 0XFFFF;                     /* 得到总的高电平时间 */
            temp += g_timxchy_cap_val;
            g_timxchy_cap_sta = 0;              /* 开启下一次捕获 */

            if (atk_ultrasonic_distance(temp) > 560)
            {
                printf("超过测距范围\r\n");
            }
            else
            {
                printf("测距距离:%.2f cm\r\n", atk_ultrasonic_distance(temp));  /* 测距结果 */
            }
        }
        
        /* ================== 新增蜂鸣器控制逻辑 ================== */
        // 注意：这里再次调用测距函数获取当前距离，< 50.0 表示距离小于 50cm 时报警
        if (atk_ultrasonic_distance(temp) > 0 && atk_ultrasonic_distance(temp) < 50.0) 
        {
            buzzer_cnt++;
            // 因为下面有 delay_ms(100)，计数 10 次就是 1000ms (1秒)
            if (buzzer_cnt >= 10) 
            {
                buzzer_cnt = 0;
                buzzer_state = !buzzer_state;   // 切换蜂鸣器状态
                
                if (buzzer_state == 1)
                    atk_buzzer_on();            // 开启蜂鸣器
                else
                    atk_buzzer_off();           // 关闭蜂鸣器
            }
        }
        else 
        {
            // 距离安全或超过量程时，强制关闭蜂鸣器并重置状态
            atk_buzzer_off();
            buzzer_cnt = 0;
            buzzer_state = 0;
        }
        /* ======================================================== */

        t++;
        if (t > 2)                              /* 200ms进入一次 */
        {
            t = 0;
            LED0_TOGGLE();                      /* LED0闪烁，提示程序运行 */
        }
        delay_ms(100);
    }
}

