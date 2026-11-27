/*
 * key.h
 *
 *  Created on: Nov 25, 2026
 *      Author: 14170
 */

#ifndef KEY_H_
#define KEY_H_

#include "main.h"

//为每颗按钮创建一个按钮句柄专门来存储这颗按钮的特有的信息
typedef struct
{
	GPIO_TypeDef *GPIO_Port;//按键的IO引脚端口号
	uint16_t GPIO_Pin;//按键的引脚编号
	void (*ClickedCallback)(void);//按键点击后的回调函数

	GPIO_PinState Previous;//上一时刻按钮的值
	GPIO_PinState Current;//当前时刻按钮的值
}KeyHandle_TypeDef;

void Key_Init(KeyHandle_TypeDef *Handle);
void Key_Scan(KeyHandle_TypeDef *Handle);

#endif /* KEY_H_ */
