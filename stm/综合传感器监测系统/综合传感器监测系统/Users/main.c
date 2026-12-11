/**
 ****************************************************************************************************
 * @file    main.c
 * @brief   综合传感器系统 —— 主程序
 ****************************************************************************************************
 */
#include "./SYSTEM/sys/sys.h"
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
#include "demo.h"

int main(void)
{
    HAL_Init();                             /* 初始化 HAL 库 */
    sys_stm32_clock_init(RCC_PLL_MUL9);     /* 设置时钟 72MHz */
    delay_init(72);                         /* 延时初始化 */
    usart_init(115200);                     /* 串口初始化 115200 */

    led_init();                             /* LED 初始化 */
    key_init();                             /* 按键初始化 */
    adc_init();                             /* ADC 初始化（三路共用） */
    atk_ntc_init();                         /* 热敏传感器 */
    atk_light_init();                       /* 光敏传感器 */
    atk_smoke_init();                       /* 烟雾传感器 */
    atk_flame_init();                       /* 火焰传感器 */
    atk_fan_init();                         /* 风扇 PWM */
    atk_buzzer_init();                      /* 蜂鸣器 */

    atk_oled_init();                        /* OLED 初始化 */
    atk_oled_clear();                       /* 清屏 */
    atk_oled_show_string(0, 0, "SENSOR MONITOR", 16);   /* 标题，只画一次 */
    atk_oled_refresh_gram();                /* 刷新到屏幕 */

    printf("\r\n");
    printf("********************************\r\n");
    printf("*   综合传感器监测系统         *\r\n");
    printf("********************************\r\n");
    printf("温度 > 24度  -> 风扇转\r\n");
    printf("检测到烟雾   -> 蜂鸣器报警 + 流水灯亮\r\n");
    printf("检测到火焰   -> OLED 显示 Fire + 流水灯\r\n");
    printf("亮度 < 5     -> 流水灯跑起来\r\n");
    printf("按键         -> 消警 / 关闭光敏流水灯\r\n");
    printf("\r\n");

    demo_run();                             /* 进入主循环 */
}
