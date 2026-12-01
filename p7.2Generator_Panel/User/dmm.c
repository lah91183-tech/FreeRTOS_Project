/*
 * dmm.c
 *
 *  Created on: Sep 5, 2026
 *      Author: liuyu
 */

#include "FreeRTOS.h"
#include "queue.h"
#include "dmm.h"
#include "main.h"
#include "event_groups.h"
#include "lcd_task.h"

static QueueHandle_t xMailboxForDMM;
extern ADC_HandleTypeDef hadc1;
extern TIM_HandleTypeDef htim2;

static uint8_t DMM_GetRange(void);
static float DMM_GetValue(uint8_t Range, float Vadc);

//
// @作用：对DMM模块进行初始化
//
void DMM_Init(void)
{
	xMailboxForDMM = xQueueCreate(1, sizeof(DMMData_t));

	//ADC初始化
	HAL_ADCEx_Calibration_Start(&hadc1);//校准
	HAL_ADCEx_InjectedStart_IT(&hadc1);//注入序列
	HAL_TIM_Base_Start(&htim2);//打开定时器2
}

//
// @作用：获取DMM模块的测量结果
//
DMMData_t DMM_GetData(void)
{
	DMMData_t data = {0};

	xQueuePeek(xMailboxForDMM, &data, 0);

	return data;
}

//
//@作用：ADC注入序列转换完成的中断回调函数
//
void HAL_ADCEx_InjectedConvCpltCallback(ADC_HandleTypeDef* hadc)
{
	if(hadc->Instance == ADC1)
	{
	    DMMData_t data;
	    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

	    //使用内部参考源改善测量结果
	    float Vdda = 4095.0f / HAL_ADCEx_InjectedGetValue(hadc, ADC_INJECTED_RANK_2) * 1.20f;

	    // 计算ADC_IN9的电压
	    float Vdmm = HAL_ADCEx_InjectedGetValue(hadc, ADC_INJECTED_RANK_1) / 4095.0f * Vdda;

	    //计算稳压电源的值
	    float Vpwr = HAL_ADCEx_InjectedGetValue(&hadc1, ADC_INJECTED_RANK_3) / 4095.0f * Vdda * 13.0f;

	    // 把原始数据直接覆写到邮箱里
	    data.Range = DMM_GetRange();
	    data.Value = DMM_GetValue(data.Range, Vdmm);
	    data.Vdda = Vdda;
	    data.Vpwr = Vpwr;

	    // 使用FromISR版本的API
	    // 覆写邮箱数据
	    xQueueOverwriteFromISR(xMailboxForDMM, &data, &xHigherPriorityTaskWoken);

	    //事件组
	    extern EventGroupHandle_t xEventGroupForLCD;
	    xEventGroupSetBitsFromISR(xEventGroupForLCD, DMM_LABEL_REPAINT_BIT | PWR_LABEL_REPAINT_BIT, &xHigherPriorityTaskWoken);

	    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
	}

	//	if(hadc->Instance == ADC1)
	//	{
	//		float vadc = HAL_ADCEx_InjectedGetValue(hadc, ADC_INJECTED_RANK_1) / 4095 * 3.3;
	//	}

}

//
// @作用: 获取数字万用表的挡位信息
// @返回: 0 - 50V电压挡，1 - 10V电压挡，2 - 2V电压挡，3 - 1k电阻挡，4 - 10k电阻挡，5 - 100k电阻挡，6 - 1M电阻挡
//
static uint8_t DMM_GetRange(void)
{
    if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == GPIO_PIN_SET)
    {
        return 0; // 50V
    }
    else if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_13) == GPIO_PIN_SET)
    {
        return 1; // 10V
    }
    else if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14) == GPIO_PIN_SET)
    {
        return 2; // 2V
    }
    else if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_7) == GPIO_PIN_SET)
    {
        return 6; // 1MΩ
    }
    else if(HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_6) == GPIO_PIN_SET)
    {
        return 5; // 100kΩ
    }
    else if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_15) == GPIO_PIN_SET)
    {
        return 4; // 10kΩ
    }
    else
    {
        return 3; // 1kΩ
    }
}

//
//@作用：获取电压和电阻
//@参数：Range - 挡位
//@参数：Vadc - adc电压，用于计算Vin
//@返回：Vin - 输入电压值
//
static float DMM_GetValue(uint8_t Range, float Vadc)
{
	if(Range <= 2)  // 电压挡
	{
	    const float R1[] = {960.0e3f, 800.0e3f, 0.0f};
	    const float R2[] = {40.0e3f, 200.0e3f, 1.0e6f};
	    float Vin = (2.0f * Vadc - 2.0f) * (R1[Range] + R2[Range]) / R2[Range];
	    return Vin;
	}

	else  //电阻档
	{
		const float R3[] = {200.0f, 2.0e3f, 20.0e3f, 200.0e3f};

		float R4 = (2.0f * Vadc - 2.0f) / (4.5f - 2.0f * Vadc) * R3[Range - 3];

		float Rin = R4 * 1.0e6f / (1.0e6f - R4);

		return Rin;
	}
}

