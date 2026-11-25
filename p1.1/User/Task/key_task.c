/*
 * keyTask.c
 *
 *  Created on: Nov 25, 2026
 *      Author: 14170
 */

#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include <string.h>



//按键不按引脚为1，按下引脚为0
void vKeyTask(void *pvParameters)
{
	GPIO_PinState xPrevious = 1;//前一次的值
	GPIO_PinState xCurrent = 1;//当前值

	for(;;)
	{
		xCurrent = HAL_GPIO_ReadPin(KEY1_GPIO_Port, KEY1_Pin);

		//判断按键是否抬起，即判断上升沿
		if(xPrevious == GPIO_PIN_RESET && xCurrent == GPIO_PIN_SET)
		{
			extern UART_HandleTypeDef huart1;
			//USART1打印字符串
			HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY1 Clicked.\n", strlen("KEY1 Clicked.|n"), HAL_MAX_DELAY);
		}

		xPrevious = xCurrent;

		vTaskDelay(pdMS_TO_TICKS(10));//延迟是为了让比key任务优先级更低的任务得到执行

		//按钮值10ms读取一次，不需要进行按键消抖是因为抖动时间一般小于1ms
	}
}
