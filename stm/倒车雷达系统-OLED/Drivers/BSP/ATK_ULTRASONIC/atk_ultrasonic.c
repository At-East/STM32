/**
 ****************************************************************************************************
 * @file        atk_ultrasonic.c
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

#include "./BSP/ATK_ULTRASONIC/atk_ultrasonic.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/TIM/gtim.h"

/**
 * @brief   初始化超声波测距模块
 * @param   无
 * @retval  无
 */
void atk_ultrasonic_init(void)
{
    GPIO_InitTypeDef gpio_init_struct;
    /* 使能GPIO端口时钟 */
    TRIG_GPIO_CLK_ENABLE();
    
    /* 配置TRIG控制引脚 */
    gpio_init_struct.Pin = TRIG_GPIO_PIN;                   /* TRIG引脚 */
    gpio_init_struct.Mode = GPIO_MODE_OUTPUT_PP;            /* 推挽输出 */
    gpio_init_struct.Pull = GPIO_PULLUP;                    /* 不上下拉 */
    gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;          /* 高速 */
    HAL_GPIO_Init(TRIG_GPIO_PORT, &gpio_init_struct);       /* 初始化TRIG引脚 */
    
    /* 配置PA3(TIM2_CH4)去捕获ECHO的输出的高电平持续时间 */
    gtim_timx_cap_chy_init(0xFFFF - 1, 72 - 1);             /* 以1Mhz的频率计数 捕获 */
}

/**
 * @brief   开启测距
 * @param   无
 * @retval  无
 */
void atk_ultrasonic_start(void)
{
    TRIG(1);
    delay_us(50);
    TRIG(0);
}

/**
 * @brief   测距函数
 * @param   high_timer ： ECHO 高电平持续时间
 * @retval  测距距离 单位cm
 */
float atk_ultrasonic_distance(uint32_t high_timer)
{
    atk_ultrasonic_start();
    return ((float)(high_timer * 170) / 10000.0f);  /* 距离 = ECHO高电平时间时间 * 340/2。（其中声速：340M/S） */
}

