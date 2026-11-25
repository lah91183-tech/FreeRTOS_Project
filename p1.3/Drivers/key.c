/*
 * key.c
 *
 *  Created on: Nov 25, 2026
 *      Author: 14170
 */
#include "key.h"
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include <string.h>

//硬件条件，按键不按引脚为1，按下引脚为0
void Key_Init(KeyHandle_TypeDef *Handle)
{
	Handle->Previous = GPIO_PIN_SET;//前一次的值
	Handle->Current = GPIO_PIN_SET;//当前值
}

void Key_Scan(KeyHandle_TypeDef *Handle)
{
	Handle->Current = HAL_GPIO_ReadPin(Handle->GPIO_Port, Handle->GPIO_Pin);

	//判断按键是否抬起，即判断上升沿
	if(Handle->Previous == GPIO_PIN_RESET && Handle->Current == GPIO_PIN_SET)
	{
		Handle->ClickedCallback();

		extern UART_HandleTypeDef huart1;
		//USART1打印字符串
		HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY1 Clicked.\r\n", strlen("KEY1 Clicked.\r\n"), HAL_MAX_DELAY);
	}

	Handle->Previous = Handle->Current;

}
