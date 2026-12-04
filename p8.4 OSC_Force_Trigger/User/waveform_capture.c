/*
 * waveform_capture.c
 *
 *  Created on: Dec 3, 2026
 *      Author: 14170
 */

#include "main.h"
#include "dmm.h"
#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd_task.h"
#include "timers.h"

extern TIM_HandleTypeDef htim3;
static uint16_t rawData[1024];
extern ADC_HandleTypeDef hadc1;
static float waveform[1024];
extern EventGroupHandle_t xEventGroupForLCD;
TimerHandle_t xForceTriggerTimer;

static void vForceTriggerTimerCallback(TimerHandle_t xTimer);

void WaveformCapture_Init(void)
{
	HAL_TIM_Base_Start(&htim3);

	xForceTriggerTimer = xTimerCreate("Force Trigger Timer", pdMS_TO_TICKS(100), pdTRUE, NULL, vForceTriggerTimerCallback);

	xTimerStart(xForceTriggerTimer,portMAX_DELAY);
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin == GPIO_PIN_3)
	{
		HAL_NVIC_DisableIRQ(EXTI3_IRQn);
		HAL_ADC_Start_DMA(&hadc1, (uint32_t *)rawData, 1024);

		//复位软件定时器
		BaseType_t xHigherPriorityTaskWoken = pdFALSE;

		xTimerResetFromISR(xForceTriggerTimer, &xHigherPriorityTaskWoken);

		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);

	}
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
	if(hadc->Instance == ADC1)
	{
		float Vdda = DMM_GetDataFromISR().Vdda;

		for(int i=0; i<1024; i++)
		{
			waveform[i] = rawData[i] / 4095.0f * Vdda * 2.0f - 2.5f;
		}

		BaseType_t xHigherPriorityTaskWoken = pdFALSE;

		xEventGroupSetBitsFromISR(xEventGroupForLCD, WAVEFORM_PANEL_REPAINT_BIT, &xHigherPriorityTaskWoken);

		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);

		//清楚旧的标志位
		__HAL_GPIO_EXTI_CLEAR_FLAG(GPIO_PIN_3);
		HAL_NVIC_ClearPendingIRQ(EXTI3_IRQn);

		//恢复中断
		HAL_NVIC_EnableIRQ(EXTI3_IRQn);
	}
}

float *WaveformCapture_GetWaveform(void)
{
    return waveform;
}

int WaveformCapture_GetWaveformLength(void)
{
    return 1024;
}

static void vForceTriggerTimerCallback(TimerHandle_t xTimer)
{
    HAL_NVIC_DisableIRQ(EXTI3_IRQn); // 关闭 EXTI3 中断，防止代码执行期间被打断

    // 清除旧的中断标志
    __HAL_GPIO_EXTI_CLEAR_FLAG(GPIO_PIN_3);
    HAL_NVIC_ClearPendingIRQ(EXTI3_IRQn);

    __HAL_GPIO_EXTI_GENERATE_SWIT(GPIO_PIN_3); // 使用软件方式产生EXTI中断

    HAL_NVIC_EnableIRQ(EXTI3_IRQn); // 恢复 EXTI3 中断
}

