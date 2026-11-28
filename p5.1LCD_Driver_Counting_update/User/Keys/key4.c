/*
 * key4.c
 *
 *  Created on: Nov 26, 2026
 *      Author: 14170
 */

#include <key.h>
#include <string.h>
#include "buzzer_task.h"

//句柄
static KeyHandle_TypeDef hKEY4;

//回调函数
static void KEY4_ClickerCallback(void);

//按键1初始化
void Key4_Init(void)
{
	hKEY4.GPIO_Port = KEY4_GPIO_Port;
	hKEY4.GPIO_Pin = KEY4_Pin;
	hKEY4.ClickedCallback = KEY4_ClickerCallback;
	Key_Init(&hKEY4);
}

void Key4_Scan(void)
{
	Key_Scan(&hKEY4);
}

//回调函数
void KEY4_ClickerCallback(void)
{
	Buzzer_Beep();
}


//void KEY4_ClickerCallback(void)
//{
//	extern UART_HandleTypeDef huart1;
//
//	HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY4 Clicked.\n", strlen("KEY4 Clicked.\n"), HAL_MAX_DELAY);
//}

