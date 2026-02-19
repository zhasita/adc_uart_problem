/*
 * adc.c
 *
 *  Created on: 2026年1月16日
 *      Author: Administrator
 */
#include "bsp_adc.h"
#include "led/bsp_led.h"
#include "stdio.h"
//ADC转换完成标志位
volatile bool scan_complete_flag = false;

void adc_callback(adc_callback_args_t * p_args)
{
    FSP_PARAMETER_NOT_USED(p_args);
    scan_complete_flag = true;
    LED2_TOGGLE;
}

void ADC_Init(void)
{
    fsp_err_t err;
    err = R_ADC_Open(&g_adc0_ctrl, &g_adc0_cfg);
    err = R_ADC_ScanCfg(&g_adc0_ctrl, &g_adc0_channel_cfg);
    assert(FSP_SUCCESS == err);
}

/* 进行ADC采集，读取ADC数据并转换结果 */
//double Read_ADC_Voltage_Value(void)
//{
//    uint16_t adc_data;
//    double a0;
//
//    (void)R_ADC_ScanStart(&g_adc0_ctrl);
//    while (!scan_complete_flag) //等待转换完成标志
//    {
//        ;
//    }
//    scan_complete_flag = false; //重新清除标志位
//
//    /* 读取通道0数据 */
//    R_ADC_Read(&g_adc0_ctrl, ADC_CHANNEL_0, &adc_data);
//    /* ADC原始数据转换为电压值（ADC参考电压为3.3V） */
//    a0 = (double)(adc_data*3.3/4095);
//
//    return a0;
//}
double Read_ADC_Voltage_Value(void)
{
    fsp_err_t err;
    uint16_t adc_data;
    uint32_t timeout = 1000000; // 增加一个大的超时计数

    // 1. 检查启动是否成功
    err = R_ADC_ScanStart(&g_adc0_ctrl);
    if (FSP_SUCCESS != err)
    {
        // 如果这里报错，通常是由于 ADC 未 Open 或通道未配置
        printf("ADC ScanStart Error: 0x%X\r\n", err);
        return 0;
    }

    // 2. 带有超时的等待
    while (!scan_complete_flag && timeout > 0)
    {
        timeout--;
    }

    if (timeout == 0)
    {
        // 如果触发了超时，说明中断确实没进来
        printf("ADC Wait Timeout! Callback never triggered.\r\n");
        return 0;
    }

    scan_complete_flag = false;

    /* 读取通道0数据 */
    R_ADC_Read(&g_adc0_ctrl, ADC_CHANNEL_0, &adc_data);
    return (double)(adc_data * 3.3 / 4095.0);
}

