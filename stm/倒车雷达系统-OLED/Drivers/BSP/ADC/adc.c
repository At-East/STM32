#include "./BSP/ADC/adc.h"
#include "./SYSTEM/delay/delay.h"

ADC_HandleTypeDef g_adc_handle;

/**
 * @brief       ADC1 初始化（12 位、右对齐、单次转换、软件触发）
 * @param       无
 * @retval      无
 */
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

/**
 * @brief       ADC 底层初始化（时钟、GPIO 模式）
 * @param       hadc : ADC 句柄
 * @retval      无
 * @note        只把 PA2 配成模拟输入，PA4 / PA5 保持默认状态，不再占用。
 */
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

        /* 只配置热敏电阻这一路模拟输入 */
        gpio_init_struct.Pin  = ADC_NTC_GPIO_PIN;
        gpio_init_struct.Mode = GPIO_MODE_ANALOG;
        HAL_GPIO_Init(ADC_NTC_GPIO_PORT, &gpio_init_struct);
    }
}

/**
 * @brief       单次读取指定通道
 * @param       ch : ADC 通道
 * @retval      12 位 ADC 值
 */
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

/**
 * @brief       多次采样取平均，减小读数抖动
 * @param       ch    : ADC 通道
 * @param       times : 采样次数
 * @retval      平均值
 */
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
