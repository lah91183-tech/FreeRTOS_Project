/*
 * dmm.c
 *
 *  Created on: Sep 5, 2026
 *      Author: liuyu
 */

#include "FreeRTOS.h"
#include "queue.h"
#include "dmm.h"

static QueueHandle_t xMailboxForDMM;

//
// @作用：对DMM模块进行初始化
//
void DMM_Init(void)
{
	xMailboxForDMM = xQueueCreate(1, sizeof(DMMData_t));

	DMMData_t data = {.Range = 1, .Value = 4.9f};

	xQueueOverwrite(xMailboxForDMM, &data);
}

//
// @作用：获取DMM模块的测量结果
//
DMMData_t DMM_GetData(void)
{
	DMMData_t data = {0};

	xQueuePeek(xMailboxForDMM, &data, 0);

	return data;
}
