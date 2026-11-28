/*
 * key2.c
 *
 *  Created on: Nov 26, 2026
 *      Author: 14170
 */

#include <key.h>
#include <string.h>
#include "buzzer_task.h"

//句柄
static KeyHandle_TypeDef hKEY2;

//回调函数
static void KEY2_ClickerCallback(void);

//按键1初始化
void Key2_Init(void)
{
	hKEY2.GPIO_Port = KEY2_GPIO_Port;
	hKEY2.GPIO_Pin = KEY2_Pin;
	hKEY2.ClickedCallback = KEY2_ClickerCallback;
	Key_Init(&hKEY2);
}

void Key2_Scan(void)
{
	Key_Scan(&hKEY2);
}

//回调函数
void KEY2_ClickerCallback(void)
{
	Buzzer_Beep();
}

//void KEY2_ClickerCallback(void)
//{
//	extern UART_HandleTypeDef huart1;
//
//	HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY2 Clicked.\n", strlen("KEY2 Clicked.\n"), HAL_MAX_DELAY);
//}


