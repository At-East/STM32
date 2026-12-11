/**
 ****************************************************************************************************
 * @file        demo.c
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.0
 * @date        2024-11-01
 * @brief       热敏传感器 测试代码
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
#include "./BSP/ATK_NTC/atk_ntc.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/LED/led.h"
#include "./BSP/ADC/adc.h"
#include "./BSP/ATK_FAN/atk_fan.h"
#include "./BSP/ATK_BUZZER/atk_buzzer.h"

/**
 * @brief       例程演示入口函数
 * @param       无
 * @retval      无
 */
void demo_run(void)
{
    uint16_t adcx;
    float temp;
    
    // 定义蜂鸣器控制相关的变量
    uint16_t buzzer_cnt = 0;       // 计时计数器
    uint8_t buzzer_state = 0;      // 蜂鸣器当前状态 (0: 关, 1: 开)

    atk_ntc_init(); 
    atk_fan_init();
    atk_buzzer_init();                      

    while (1)
    {
        adcx = adc_get_result_average(ADC_ADCX_CHY, 10);        
        temp = (float)adcx * (3.3 / 4096);                     
        printf("热敏电阻传感器 AD模拟量: %d, 电压值: %.2fV\r\n", adcx, temp); 
        printf("NTC温度值: %.2fC\r\n", atk_ntc_get_temp(adcx)); 

        if (ATK_NTC_DO == GPIO_PIN_RESET)
        {
            printf("温度超过阈值！\r\n");
        }
        else
        {
            printf("温度未超过阈值！\r\n");
        }
                 
        if (atk_ntc_get_temp(adcx) >= 27)
        {
            atk_fan_pwm_set(45);
            
            // --- 间歇性蜂鸣器逻辑开始 ---
            buzzer_cnt++;
            if (buzzer_cnt >= 2) // 10 * 50ms = 500ms 翻转一次状态
            {
                buzzer_state = !buzzer_state; // 状态取反 (0变1，1变0)
                ATK_BUZZER(buzzer_state);     // 根据状态控制蜂鸣器
                buzzer_cnt = 0;               // 计数器清零，重新计时
            }
            // --- 间歇性蜂鸣器逻辑结束 ---
        }
        else if (atk_ntc_get_temp(adcx) < 26)
        {
            atk_fan_pwm_set(0);
            
            // 温度降下来，关闭蜂鸣器并重置相关变量
            ATK_BUZZER(0);
            buzzer_cnt = 0;    
            buzzer_state = 0;  
        }
        
        delay_ms(50);
        printf("\r\n");
    }
}
