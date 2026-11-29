/*
 * test.c
 *
 *  Created on: Nov 24, 2026
 *      Author: 14170
 */
#include "stm32f1xx_hal.h"
#include <string.h>

extern UART_HandleTypedef huart1;


void SayHelloWorld(void){
	const char *str = "Hello World\n";

	HAL_UART_Transmit(&huart1, (const uint8_t *)str, strlen(str), HAL_MAX_DELAY);
}
