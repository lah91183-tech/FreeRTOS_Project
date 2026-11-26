/*
 * key1.c
 *
 *  Created on: Nov 26, 2026
 *      Author: 14170
 */

#include "key.h"
#include <string.h>
#include "buzzer_task.h"

//句柄
static KeyHandle_TypeDef hKEY1;

//回调函数
static void KEY1_ClickerCallback(void);

//按键1初始化
void Key1_Init(void)
{
	hKEY1.GPIO_Port = KEY1_GPIO_Port;
	hKEY1.GPIO_Pin = KEY1_Pin;
	hKEY1.ClickedCallback = KEY1_ClickerCallback;
	Key_Init(&hKEY1);
}

void Key1_Scan(void)
{
	Key_Scan(&hKEY1);
}


//回调函数
void KEY1_ClickerCallback(void)
{
	Buzzer_Beep();
}


//void KEY1_ClickerCallback(void)
//{
//	extern UART_HandleTypeDef huart1;
//	//USART1打印字符串
//	HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY1 Clicked.\n", strlen("KEY1 Clicked.\n"), HAL_MAX_DELAY);
//}
