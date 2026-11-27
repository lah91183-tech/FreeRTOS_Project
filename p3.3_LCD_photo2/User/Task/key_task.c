/*
 * keyTask.c
 *
 *  Created on: Nov 25, 2026
 *      Author: 14170
 */
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "key.h"
#include <string.h>
#include "key1.h"
#include "key2.h"
#include "key3.h"
#include "key4.h"
#include "key_up.h"
#include "key_down.h"



void KeyTask(void *pvParameters)
{
	//按键1、2、3、4、up、down初始化
	Key1_Init();
	Key2_Init();
	Key3_Init();
	Key4_Init();
	Key_Up_Init();
	Key_Down_Init();


	for(;;)
	{
		//扫描获得按键状态
		Key1_Scan();
		Key2_Scan();
		Key3_Scan();
		Key4_Scan();
		Key_Up_Scan();
		Key_Down_Scan();

		vTaskDelay(pdMS_TO_TICKS(10));//延迟是为了让比key任务优先级更低的任务得到执行

		//按钮值10ms读取一次，不需要进行按键消抖是因为抖动时间一般小于1ms
	}
}






