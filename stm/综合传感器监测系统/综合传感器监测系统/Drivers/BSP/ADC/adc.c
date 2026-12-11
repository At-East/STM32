#include "./BSP/ADC/adc.h"
#include "./SYSTEM/delay/delay.h"

ADC_HandleTypeDef g_adc_handle;

void adc_init(void)
{
    g_adc_handle.Instance                   = ADC_ADCX;
    g_adc_handle.Init.DataAlign             = ADC_DATAALIGN_RIGHT;
    g_adc_handle.Init.ScanConvMode          = ADC_SCAN_DISABLE;
    g_adc_handle.Init.ContinuousConvMode    = DISABLE;
    g_adc_handle.Init.NbrOfConversion       = 1;
    g_adc_handle.Init.DiscontinuousConvMode = DISABLE;
    g_adc_handle.Init.NbrOfDiscConversion   = 0;
    g_adc_handle.Init.ExternalTrigConv      = ADC_SOFTWARE_START;
    HAL_ADC_Init(&g_adc_handle);
    HAL_ADCEx_Calibration_Start(&g_adc_handle);
}

void HAL_ADC_MspInit(ADC_HandleTypeDef *hadc)
{
    if (hadc->Instance == ADC_ADCX)
    {
        GPIO_InitTypeDef gpio_init_struct = {0};
        RCC_PeriphCLKInitTypeDef adc_clk_init = {0};

        ADC_ADCX_CLK_ENABLE();
        ADC_GPIO_CLK_ENABLE();

        adc_clk_init.PeriphClockSelection = RCC_PERIPHCLK_ADC;
        adc_clk_init.AdcClockSelection    = RCC_ADCPCLK2_DIV6;      /* 72M/6 = 12MHz */
        HAL_RCCEx_PeriphCLKConfig(&adc_clk_init);

        /* 三路模拟输入引脚统一配置为模拟模式 */
        gpio_init_struct.Pin  = ADC_NTC_GPIO_PIN | ADC_LIGHT_GPIO_PIN | ADC_SMOKE_GPIO_PIN;
        gpio_init_struct.Mode = GPIO_MODE_ANALOG;
        HAL_GPIO_Init(GPIOA, &gpio_init_struct);
    }
}

/* 单次读取指定通道的平均值（内部完成通道切换） */
uint16_t adc_read(uint32_t ch)
{
    ADC_ChannelConfTypeDef adc_ch_conf = {0};

    adc_ch_conf.Channel      = ch;
    adc_ch_conf.Rank         = ADC_REGULAR_RANK_1;
    adc_ch_conf.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;
    HAL_ADC_ConfigChannel(&g_adc_handle, &adc_ch_conf);

    HAL_ADC_Start(&g_adc_handle);
    HAL_ADC_PollForConversion(&g_adc_handle, 10);
    return (uint16_t)HAL_ADC_GetValue(&g_adc_handle);
}

uint16_t adc_read_avg(uint32_t ch, uint8_t times)
{
    uint32_t sum = 0;
    uint8_t  i;

    if (times == 0)
    {
        times = 1;
    }
    for (i = 0; i < times; i++)
    {
        sum += adc_read(ch);
    }
    return (uint16_t)(sum / times);
}
