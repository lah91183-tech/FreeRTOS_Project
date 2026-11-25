/*
 * keyTask.c
 *
 *  Created on: Nov 25, 2026
 *      Author: 14170
 */
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "key.h"
#include <string.h>

static KeyHandle_TypeDef hKEY1;//key1按键的句柄

void KEY1_ClickerCallback(void);//key1函数的回调函数


void KeyTask(void *pvParameters)
{
	hKEY1.GPIO_Port = KEY1_GPIO_Port;
	hKEY1.GPIO_Pin = KEY1_Pin;
	hKEY1.ClickedCallback = KEY1_ClickerCallback;

	Key_Init(&hKEY1);

	for(;;)
	{
		Key_Scan(&hKEY1);

		vTaskDelay(pdMS_TO_TICKS(10));//延迟是为了让比key任务优先级更低的任务得到执行

		//按钮值10ms读取一次，不需要进行按键消抖是因为抖动时间一般小于1ms
	}
}

void KEY1_ClickerCallback(void)
{
	extern UART_HandleTypeDef huart1;
	//USART1打印字符串
	HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY1 Clicked.\r\n", strlen("KEY1 Clicked.\r\n"), HAL_MAX_DELAY);
}

