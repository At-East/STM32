/**
 ****************************************************************************************************
 * @file    demo.c
 * @brief   综合传感器系统
 *
 *  1. 温度 > 24 度        -> 风扇转
 *  2. 检测到烟雾          -> 蜂鸣器报警 + 流水灯亮
 *  3. 检测到火焰          -> OLED 显示 "Fire" + 流水灯亮（蜂鸣器不响）
 *  4. 亮度 < 5            -> 流水灯跑起来
 *  5. 串口一直回传温度、烟雾和火焰状态
 *  6. 按板载/外接按键     -> 烟雾报警时消警；关掉光敏点亮的流水灯
 ****************************************************************************************************
 */
#include "demo.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/LED/led.h"
#include "./BSP/KEY/key.h"
#include "./BSP/ADC/adc.h"
#include "./BSP/ATK_NTC/atk_ntc.h"
#include "./BSP/ATK_LIGHT/atk_light.h"
#include "./BSP/ATK_SMOKE/atk_smoke.h"
#include "./BSP/ATK_FLAME/atk_flame.h"
#include "./BSP/ATK_FAN/atk_fan.h"
#include "./BSP/ATK_BUZZER/atk_buzzer.h"
#include "./BSP/ATK_OLED/atk_oled.h"
#include <stdio.h>

void demo_run(void)
{
    uint16_t adc_ntc;       /* 热敏 ADC 值 */
    uint16_t adc_smoke;     /* 烟雾 ADC 值 */
    uint16_t adc_light;     /* 光敏 ADC 值 */
    float    temp;          /* 温度 */
    float    ppm;           /* 烟雾浓度 */
    uint8_t  light;         /* 亮度 0~100 */
    uint8_t  flame;         /* 1 = 检测到火焰，0 = 没有火焰 */
    uint8_t  smoke_alarm;   /* 1 = 烟雾浓度超过阈值 */
    uint8_t  beep_en = 1;   /* 1 = 蜂鸣器可以响，0 = 已消警 */
    uint8_t  dark;          /* 1 = 环境太暗，需要点亮流水灯 */
    uint8_t  light_en = 1;  /* 1 = 暗时允许流水灯亮，0 = 已按键关掉 */
    uint8_t  led_step = 0;  /* 流水灯当前亮到第几个 */
    uint8_t  key_flag = 0;  /* 1 = 在延时期间检测到按键 */
    uint8_t  i;             /* 延时循环计数 */
    char     oled_buf[24];  /* OLED 显示缓冲 */

    while (1)
    {
        if (key_scan(0) != 0)           /* 先抓一次按键，防止漏按 */
        {
            key_flag = 1;
        }

        /* ---------------- 1. 读热敏，控制风扇 ---------------- */
        adc_ntc = adc_read_avg(ADC_NTC_CH, 10);
        temp    = atk_ntc_get_temp(adc_ntc);

        if (temp > TEMP_ON_TH)
        {
            atk_fan_set(FAN_SPEED);         /* 高于阈值：风扇转 */
        }
        else
        {
            atk_fan_set(0);                 /* 低于阈值：停 */
        }

        /* ---------------- 2. 读烟雾 ---------------- */
        adc_smoke = adc_read_avg(ADC_SMOKE_CH, 10);
        ppm       = atk_smoke_get_ppm(adc_smoke);

        /* ---------------- 3. 读火焰 ---------------- */
        flame = atk_flame_detected();       /* 1 = 有火焰，0 = 没有 */

        /* ---------------- 4. 读光敏 ---------------- */
        adc_light = adc_read_avg(ADC_LIGHT_CH, 10);
        light     = atk_light_get_val(adc_light);

        /* 环境变亮后，重新允许流水灯点亮 */
        if (light < LIGHT_DARK_TH)
        {
            dark = 1;
        }
        else
        {
            dark = 0;
            light_en = 1;
        }

        /* ---------------- 5. 报警判断 ---------------- */
        /* 烟雾和火焰分开处理：蜂鸣器只听烟雾的，火焰不响 */
        if (ppm > SMOKE_PPM_TH)
        {
            smoke_alarm = 1;
        }
        else
        {
            smoke_alarm = 0;
        }

        /* ---------------- 6. 流水灯 ---------------- */
        /* 有烟雾、有火焰  或者  环境太暗（且没有被按键关掉）  都让流水灯跑起来 */
        if ((smoke_alarm == 1) || (flame == 1) || ((dark == 1) && (light_en == 1)))
        {
            led_flow_one(led_step);             /* 只点亮第 led_step 个 */
            led_step++;
            if (led_step >= 8)
            {
                led_step = 0;
            }
        }
        else                                    /* 正常：全灭 */
        {
            led_flow_all_off();
            led_step = 0;
        }

        /* ---------------- 7. 蜂鸣器 ---------------- */
        /* 只有检测到烟雾才响；火焰报警只显示 Fire + 跑流水灯 */
        if (smoke_alarm == 1)
        {
            if (beep_en == 1)
            {
                ATK_BUZZER_TOGGLE();        /* 每次循环翻转一次，大约 0.5 秒响一下 */
            }
            else
            {
                ATK_BUZZER(0);              /* 已经消警，不响 */
            }
        }
        else
        {
            ATK_BUZZER(0);
            beep_en = 1;                    /* 烟雾散掉后，自动恢复报警功能 */
        }

        /* ---------------- 8. 按键：消警 / 关闭光敏流水灯（板载或外接键都行） ---------------- */
        if ((key_scan(0) != 0) || (key_flag == 1))
        {
            key_flag = 0;
            printf("按键按下\r\n");
            if (smoke_alarm == 1)           /* 烟雾报警：关掉蜂鸣器 */
            {
                beep_en = 0;
                ATK_BUZZER(0);
                printf("已消警\r\n");
            }
            else if ((flame == 0) && (dark == 1) && (light_en == 1))
            {
                /* 流水灯只是因为天暗才亮：按一下关掉 */
                light_en = 0;
                led_flow_all_off();
                led_step = 0;
                printf("流水灯已关闭\r\n");
            }
        }

        /* ---------------- 9. 串口打印 ---------------- */
        printf("温度: %.1f C, 烟雾: %.1f ppm, 火焰: %s   [ADC 热敏=%d 光敏=%d 烟雾=%d]\r\n",
               temp, ppm, flame ? "有" : "无", adc_ntc, adc_light, adc_smoke);

        /* ---------------- 10. OLED 显示 ---------------- */
        sprintf(oled_buf, "TEMP :%5.1f C ", temp);          /* 固定长度，覆盖旧内容 */
        atk_oled_show_string(0, 16, oled_buf, 16);
        sprintf(oled_buf, "SMOKE:%5.1f ppm", ppm);
        atk_oled_show_string(0, 32, oled_buf, 16);

        /* 第 4 行：有火显示 Fire，没火显示 SAFE（每行最多 16 个字符） */
        if (flame == 1)
        {
            atk_oled_show_string(0, 48, "Fire            ", 16);   /* Fire + 12 空格 = 16 */
        }
        else
        {
            atk_oled_show_string(0, 48, "SAFE            ", 16);   /* SAFE + 12 空格 = 16 */
        }
        atk_oled_refresh_gram();                            /* 刷新到屏幕 */

        /* 500ms 分成 50 次，每 10ms 扫一次按键，短按也不会漏掉 */
        for (i = 0; i < 50; i++)
        {
            if (key_scan(0) != 0)
            {
                key_flag = 1;
            }
            delay_ms(10);
        }
    }
}
