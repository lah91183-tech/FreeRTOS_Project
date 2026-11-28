/*
 * buzzer_task.c
 *
 *  Created on: Nov 26, 2026
 *      Author: 14170
 */

#include "FreeRTOS.h"
#include "semphr.h"
#include "main.h"

static SemaphoreHandle_t xBuzzerSemphr;//设置蜂鸣器二进制信号量

//初始化
void Buzzer_Init()
{
//	xBuzzerSemphr = xSemaphoreCreateBinary();
	//
	//@:创建计数信号量改进，防止信号丢失
	//@参数：uxMaxCount - 最大计数值
	//@参数：uxInitialCount - 初始信号数量
	//@返回：新创建的信号量的句柄，创建失败（内存不足）返回NULL
	//
	xBuzzerSemphr = xSemaphoreCreateCounting(10, 0);
}

void vBuzzerTask(void *pvParameters)
{
	for(;;)
	    {
	        xSemaphoreTake(xBuzzerSemphr, portMAX_DELAY);

	        // 每次取信号成功蜂鸣器鸣叫一次
	        HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_SET);   // 开始鸣叫
	        vTaskDelay(pdMS_TO_TICKS(50));         // 延迟一段时间
	        HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_RESET); // 停止鸣叫
	    }
}
void Buzzer_Beep()
{
	xSemaphoreGive(xBuzzerSemphr);
}

