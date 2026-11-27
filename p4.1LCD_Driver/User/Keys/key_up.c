/*
 * key_up.c
 *
 *  Created on: Nov 26, 2026
 *      Author: 14170
 */

#include <key.h>
#include <string.h>
#include "buzzer_task.h"

//句柄
static KeyHandle_TypeDef hKEYUp;

//回调函数
static void KEY_UP_ClickerCallback(void);

//按键1初始化
void Key_Up_Init(void)
{
	hKEYUp.GPIO_Port = KEY_UP_GPIO_Port;
	hKEYUp.GPIO_Pin = KEY_UP_Pin;
	hKEYUp.ClickedCallback = KEY_UP_ClickerCallback;
	Key_Init(&hKEYUp);
}

void Key_Up_Scan(void)
{
	Key_Scan(&hKEYUp);
}

//回调函数
void KEY_UP_ClickerCallback(void)
{
	Buzzer_Beep();
}


//void KEY_UP_ClickerCallback(void)
//{
//	extern UART_HandleTypeDef huart1;
//
//	HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY_Up Clicked.\n", strlen("KEY_Up Clicked.\n"), HAL_MAX_DELAY);
//}

