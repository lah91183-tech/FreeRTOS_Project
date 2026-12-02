/*
 * generator_panel.c
 *
 *  Created on: Dec 2, 2026
 *      Author: 14170
 */

#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd.h"
#include "lcd_task.h"



static int cursorPos = -1;  // 光标  <0：没有被选中，0：第一个，1：第二个...
static int shape = 0;       // 文字  0 - OFF，1 - SIN，2 - Triangle，3 - Square
static float freq = 1.0e3f; // 频率
extern EventGroupHandle_t xEventGroupForLCD;

//绘制面板
void GeneratorPanel_Repaint(void)
{
	// 1. 绘制洋红色的标题背景
	lcd_set_brush(0xff7bff);
	lcd_set_cursor(260, 184);
	lcd_fill_rect(60, 15);

	// 2. 绘制标题文字
	lcd_set_pen(0x000000);
	lcd_set_cursor(262, 197);
	lcd_print_string("Generato");

	// 3. 绘制面板背景
	lcd_set_brush(0xcccccc);
	lcd_set_cursor(260, 199);
	lcd_fill_rect(60, 35);

	// 4. 绘制第一个参数
	// 光标
	if(cursorPos == 0)
	{
	    lcd_set_brush(0x00ffff);
	    lcd_set_cursor(262, 202);
	    lcd_fill_rect(58, 10);
	}
	else
	{
	    lcd_set_brush(0xcccccc);
	}
	// 数字
	lcd_set_cursor(260, 212);
	lcd_set_pen(0x000000);
	if(shape == 0)
	{
	    lcd_print_string("OFF");
	}
	else if(shape == 1)
	{
	    lcd_print_string("Sin");
	}
	else if(shape == 2)
	{
	    lcd_print_string("Triangle");
	}
	else
	{
	    lcd_print_string("Square");
	}

	// 5. 绘制第二个参数
	if(cursorPos == 1)
	{
	    lcd_set_brush(0x00ffff);
	    lcd_set_cursor(262, 212);
	    lcd_fill_rect(58, 10);
	}
	else
	{
	    lcd_set_brush(0xcccccc);
	}

	lcd_set_cursor(263, 222);
	lcd_set_pen(0x000000);
	lcd_print_float_si(freq, 6, "Hz");


}

//移动光标
void GeneratorPanel_Select(void)
{
	if(cursorPos < 0) // 没有被选中
	{
		cursorPos = 0; // 执行选中操作后，光标移动到第一个参数
	}

	else //如果已经被选中
	{
		cursorPos = (cursorPos + 1) % 2;//两个参数间切换
	}

	//信号发生器面板发生变化，需要通过事件组触发重绘
	xEventGroupSetBits(xEventGroupForLCD, GEN_PANEL_REPAINT_BIT);
}

//移开光标
void GeneratorPanel_Deselect(void)
{
	if(cursorPos < 0) return;

	cursorPos = -1;

	xEventGroupSetBits(xEventGroupForLCD, GEN_PANEL_REPAINT_BIT);
}

void GeneratorPanel_Adjust(int Direction)
{
	if(cursorPos < 0) return;

	if(cursorPos == 0) // 参数1被选中，调节波形形状
	{
		shape = (shape - Direction + 4) % 4;
	}

	else if(cursorPos == 1) // 参数2被选中，调节波形频率
	{
		const float freqList[] = {50, 100, 200, 500, 1000, 2000, 5000, 10000, 50000};

		size_t len = sizeof(freqList) / sizeof(float);

		int i;

		for(i = 0; i < len; i++)
		{
			if(freqList[i] == freq)
			{
				break;
			}
		}

		i = (i + Direction +len) % len;

		freq = freqList[i];
	}

	xEventGroupSetBits(xEventGroupForLCD, GEN_PANEL_REPAINT_BIT);
}


