/**
 ****************************************************************************************************
 * @file    main.c
 * @version V1.0
 * @date    2026-12-11
 * @brief   倒车雷达系统
 *
 *          由 超声波传感器 + 热敏电阻 + 蜂鸣器 + 风扇 + OLED + 双灯泡报警器 组成：
 *            1. 超声波实时测距，OLED 显示距离（cm）
 *            2. NTC 热敏电阻测温，OLED 显示温度（℃）
 *            3. 温度高于阈值开风扇，低于阈值停风扇（带回差，避免临界点反复启停）
 *            4. 距离 < 3cm：蜂鸣器"滴 - 滴"报警，OLED 显示 WARNING
 *            5. 报警时两个小灯泡交替闪烁（左一亮右一灭），与蜂鸣器同一个节拍
 *            6. 串口同步回传距离、温度、风扇和报警状态
 *            7. 板载 KEY0 可暂时静音（灯泡继续交替闪），障碍物移开后自动恢复
 ****************************************************************************************************
 * 硬件连接（与课程各单实验的接线保持一致，只把冲突的引脚让开）
 *
 *   超声波模块      VCC   -> 3.3V/5V        TRIG -> PA8
 *                   GND   -> GND            ECHO -> PA3 (TIM2_CH4)
 *   热敏电阻模块    VCC   -> 3.3V/5V        AO   -> PA2 (ADC1_IN2)
 *                   GND   -> GND            DO   -> 不接
 *   OLED 显示屏     VCC   -> 3.3V           SCL  -> PA1
 *                   GND   -> GND            SDA  -> PA0
 *   蜂鸣器模块      VCC   -> 3.3V/5V        BZZ  -> PA11
 *                   GND   -> GND
 *   风扇模块        VCC   -> 5V             PWM  -> PB0 (TIM3_CH3)
 *                   GND   -> GND            DIR  -> PB1
 *   双灯泡报警器    灯泡1 -> PB8            灯泡2 -> PB9（低电平点亮）
 *   串口            TX    -> PA9            RX   -> PA10
 ****************************************************************************************************
 */

#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/LED/led.h"
#include "./BSP/KEY/key.h"
#include "./BSP/ADC/adc.h"
#include "./BSP/ATK_NTC/atk_ntc.h"
#include "./BSP/ATK_FAN/atk_fan.h"
#include "./BSP/ATK_BUZZER/atk_buzzer.h"
#include "./BSP/ATK_OLED/atk_oled.h"
#include "./BSP/ATK_ULTRASONIC/atk_ultrasonic.h"
#include "./BSP/ATK_WARNLIGHT/atk_warnlight.h"
#include "./BSP/TIM/gtim.h"
#include <stdio.h>

/******************************************************************************************/
/* 参数定义：改这几个宏就能调整整机行为 */

#define RADAR_WARN_CM           3.0f        /* 报警距离：小于 3cm 报警 */
#define RADAR_MAX_CM            400.0f      /* 有效量程，超出按"超量程"处理 */
#define ULTRASONIC_TIMEOUT_US   30000u      /* 等待回波超时时间 30ms（约 5 米） */

#define FAN_ON_TEMP             30.0f       /* 温度高于 30℃ 开风扇 */
#define FAN_OFF_TEMP            28.0f       /* 温度低于 28℃ 停风扇（回差 2℃） */
#define FAN_RUN_SPEED           60          /* 风扇转速 60% */

#define WARN_BLINK_TICK         15          /* 15 个 10ms 节拍 = 150ms 翻转一次 */

/******************************************************************************************/

/* 这两个变量在 gtim.c 里定义，输入捕获中断负责填它们 */
extern uint8_t  g_timxchy_cap_sta;          /* 输入捕获状态 */
extern uint16_t g_timxchy_cap_val;          /* 输入捕获值 */

static uint8_t s_buzzer_mute = 0;           /* 1 = 用户按过静音，蜂鸣器不响 */

/**
 * @brief       OLED 按 16 字符整行显示，自动补空格覆盖上一次的内容
 * @param       y      : 行坐标 0 / 16 / 32 / 48
 * @param       s      : 要显示的字符串
 * @retval      无
 * @note        驱动遇到 '\0' 就停止，字符串短了会留下旧像素，所以这里补齐 16 个字符。
 */
static void oled_line(uint8_t y, const char *s)
{
    char    buf[17];
    uint8_t n = 0;

    while ((s[n] != '\0') && (n < 16))
    {
        buf[n] = s[n];
        n++;
    }
    while (n < 16)
    {
        buf[n] = ' ';
        n++;
    }
    buf[16] = '\0';

    atk_oled_show_string(0, y, buf, 16);     /* 16 = 8x16 字体 */
}

/**
 * @brief       触发一次超声波测距，并等待回波
 * @param       dist_cm : 输出，测到的距离（cm）
 * @retval      1 = 测到有效距离，0 = 超时（超量程或模块没接好）
 * @note        ECHO 的高电平时间由 TIM2_CH4 输入捕获测量，单位 us。
 *              距离 = 高电平时间(us) × 340m/s ÷ 2 = 时间 × 0.017 cm
 */
static uint8_t radar_measure(float *dist_cm)
{
    uint32_t wait_us = 0;
    uint32_t high_us;

    atk_ultrasonic_start();                             /* 发一个 50us 的 TRIG 脉冲 */

    while ((g_timxchy_cap_sta & 0x80) == 0)             /* 等这一次捕获完成 */
    {
        delay_us(100);
        wait_us += 100;
        if (wait_us > ULTRASONIC_TIMEOUT_US)
        {
            g_timxchy_cap_sta = 0;                      /* 清掉状态，下次重新开始 */
            return 0;
        }
    }

    high_us  = (uint32_t)(g_timxchy_cap_sta & 0x3F) * 0xFFFFu;   /* 定时器溢出次数 */
    high_us += g_timxchy_cap_val;                                /* 加上剩余计数值 */
    g_timxchy_cap_sta = 0;                                       /* 允许下一次捕获 */

    *dist_cm = (float)high_us * 170.0f / 10000.0f;               /* 与驱动里的公式一致 */

    if (*dist_cm > RADAR_MAX_CM)
    {
        *dist_cm = RADAR_MAX_CM;
    }

    return 1;
}

/**
 * @brief       报警输出：蜂鸣器 + 两个灯泡交替闪烁
 * @param       warning : 1 = 进入报警，0 = 解除报警
 * @retval      无
 * @note        每 10ms 调用一次，内部自己数节拍，所以闪烁频率和主循环快慢无关。
 */
static void warn_output(uint8_t warning)
{
    static uint8_t  phase = 0;                          /* 0 = 亮灯泡1，1 = 亮灯泡2 */
    static uint16_t tick  = 0;

    if (warning == 0)                                   /* 不报警：灯全灭、蜂鸣器停 */
    {
        atk_warnlight_off();
        ATK_BUZZER(0);
        phase = 0;
        tick  = 0;
        return;
    }

    tick++;
    if (tick >= WARN_BLINK_TICK)                        /* 到节拍了就换一个灯泡 */
    {
        tick  = 0;
        phase = !phase;
    }

    if (phase == 0)
    {
        atk_warnlight_one(0);                           /* 灯泡1 亮、灯泡2 灭 */

        if (s_buzzer_mute == 0)                         /* 没静音：这一拍蜂鸣器响 */
        {
            ATK_BUZZER(1);
        }
        else
        {
            ATK_BUZZER(0);
        }
    }
    else
    {
        atk_warnlight_one(1);                           /* 灯泡2 亮、灯泡1 灭 */
        ATK_BUZZER(0);                                  /* 这一拍蜂鸣器停，形成"滴-滴" */
    }
}

/**
 * @brief       串口打印开机信息
 * @param       无
 * @retval      无
 */
static void show_mesg(void)
{
    printf("\r\n");
    printf("********************************\r\n");
    printf("*        倒车雷达系统          *\r\n");
    printf("********************************\r\n");
    printf("距离 < %.0fcm  -> 蜂鸣器报警 + OLED 显示 WARNING + 双灯交替闪\r\n", RADAR_WARN_CM);
    printf("温度 > %.0f度  -> 风扇转（%.0f度以下停）\r\n", FAN_ON_TEMP, FAN_OFF_TEMP);
    printf("板载 KEY0     -> 暂时静音（灯泡继续闪）\r\n");
    printf("\r\n");
}

int main(void)
{
    uint16_t adc_ntc;                   /* 热敏电阻的 ADC 值 */
    float    temp;                      /* 温度，单位 ℃ */
    float    dist_cm = 0.0f;            /* 距离，单位 cm */
    uint8_t  dist_ok;                   /* 1 = 这次测到有效距离 */
    uint8_t  warning;                   /* 1 = 距离小于 3cm，需要报警 */
    uint8_t  fan_on = 0;                /* 风扇状态 */
    uint8_t  i;                         /* 10ms 节拍计数 */
    char     line[24];                  /* 拼 OLED 一行的字符串 */

    HAL_Init();                                         /* 初始化 HAL 库 */
    sys_stm32_clock_init(RCC_PLL_MUL9);                 /* 时钟 72MHz */
    delay_init(72);                                     /* 延时函数 */
    usart_init(115200);                                 /* 串口 115200，printf 用 */

    led_init();                                         /* 状态灯（PA12）和板载 LED 口 */
    key_init();                                         /* 板载 KEY0(PC13) 用来静音 */
    adc_init();                                         /* ADC1：热敏接 PA2 */
    atk_fan_init();                                     /* 风扇 PWM：PB0 / PB1 */
    atk_buzzer_init();                                  /* 蜂鸣器：PA11 */
    atk_warnlight_init();                               /* 双灯泡：PB8 / PB9 */
    atk_ultrasonic_init();                              /* 超声波：TRIG=PA8，ECHO=PA3 */

    atk_oled_init();                                    /* OLED 初始化 */
    atk_oled_clear();                                   /* 清屏 */
    oled_line(0, "PARKING RADAR");                      /* 标题只写一次，后面不再刷新第 0 行 */
    atk_oled_refresh_gram();

    show_mesg();                                        /* 串口打印开机信息 */

    while (1)
    {
        /* ---------------- 1. 测距 ---------------- */
        dist_ok = radar_measure(&dist_cm);

        /* ---------------- 2. 测温 ---------------- */
        adc_ntc = adc_read_avg(ADC_NTC_CH, 10);         /* 读 10 次取平均，减小抖动 */
        temp    = atk_ntc_get_temp(adc_ntc);

        /* ---------------- 3. 风扇：带回差控制 ---------------- */
        if (temp > FAN_ON_TEMP)
        {
            fan_on = 1;
        }
        else if (temp < FAN_OFF_TEMP)
        {
            fan_on = 0;
        }
        atk_fan_set(fan_on ? FAN_RUN_SPEED : 0);

        /* ---------------- 4. 报警判断 ---------------- */
        if ((dist_ok == 1) && (dist_cm < RADAR_WARN_CM))
        {
            warning = 1;
        }
        else
        {
            warning = 0;
        }

        /* ---------------- 5. OLED 显示 ---------------- */
        if (dist_ok == 1)
        {
            sprintf(line, "DIST:%5.1f cm", dist_cm);    /* 固定 5 位宽度，读数不会跳位 */
        }
        else
        {
            sprintf(line, "DIST:  ---  cm");            /* 没有回波 */
        }
        oled_line(16, line);

        sprintf(line, "TEMP:%5.1f C", temp);
        oled_line(32, line);

        if (warning == 1)
        {
            oled_line(48, "WARNING");                   /* 距离小于 3cm */
        }
        else
        {
            oled_line(48, "SAFE");
        }
        atk_oled_refresh_gram();

        /* ---------------- 6. 串口回传 ---------------- */
        printf("距离: %6.1f cm, 温度: %5.1f C, 风扇: %s, 报警: %s\r\n",
               dist_ok ? dist_cm : -1.0f, temp,
               fan_on ? "ON" : "OFF",
               warning ? "WARNING" : "SAFE");

        /* ---------------- 7. 100ms 拆成 10 个 10ms 节拍，报警闪烁放在这里 ---------------- */
        for (i = 0; i < 10; i++)
        {
            warn_output(warning);                       /* 每 10ms 推进一次闪烁节拍 */

            if ((warning == 1) && (key_scan(0) != 0))   /* 报警时按键 = 静音 / 恢复 */
            {
                s_buzzer_mute = !s_buzzer_mute;
            }

            delay_ms(10);
        }
    }
}
