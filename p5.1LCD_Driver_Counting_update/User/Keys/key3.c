/*
 * key3.c
 *
 *  Created on: Nov 26, 2026
 *      Author: 14170
 */

#include <key.h>
#include <string.h>
#include "buzzer_task.h"

//句柄
static KeyHandle_TypeDef hKEY3;

//回调函数
static void KEY3_ClickerCallback(void);

//按键1初始化
void Key3_Init(void)
{
	hKEY3.GPIO_Port = KEY3_GPIO_Port;
	hKEY3.GPIO_Pin = KEY3_Pin;
	hKEY3.ClickedCallback = KEY3_ClickerCallback;
	Key_Init(&hKEY3);
}

void Key3_Scan(void)
{
	Key_Scan(&hKEY3);
}

//回调函数
void KEY3_ClickerCallback(void)
{
	Buzzer_Beep();
}


//void KEY3_ClickerCallback(void)
//{
//	extern UART_HandleTypeDef huart1;
//	//USART1打印字符串
//	HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY3 Clicked.\n", strlen("KEY3 Clicked.\n"), HAL_MAX_DELAY);
//}

