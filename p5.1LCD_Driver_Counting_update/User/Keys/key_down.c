/*
 * key_down.c
 *
 *  Created on: Nov 26, 2026
 *      Author: 14170
 */

#include <key.h>
#include <string.h>
#include "buzzer_task.h"

//句柄
static KeyHandle_TypeDef hKEYDown;

//回调函数
static void KEY_DOWN_ClickerCallback(void);

//按键down初始化
void Key_Down_Init(void)
{
	hKEYDown.GPIO_Port = KEY_DOWN_GPIO_Port;
	hKEYDown.GPIO_Pin = KEY_DOWN_Pin;
	hKEYDown.ClickedCallback = KEY_DOWN_ClickerCallback;
	Key_Init(&hKEYDown);

}

void Key_Down_Scan(void)
{
	Key_Scan(&hKEYDown);
}

//回调函数
void KEY_DOWN_ClickerCallback(void)
{
	Buzzer_Beep();
}


//void KEY_DOWN_ClickerCallback(void)
//{
//	extern UART_HandleTypeDef huart1;
//
//	HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY_Down Clicked.\n", strlen("KEY_Down Clicked.\n"), HAL_MAX_DELAY);
//}
