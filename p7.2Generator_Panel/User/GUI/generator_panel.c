/*
 * generator_panel.c
 *
 *  Created on: Dec 2, 2026
 *      Author: 14170
 */

#include "lcd.h"

static int cursorPos = -1;  // 光标  <0：没有被选中，0：第一个，1：第二个...
static int shape = 0;       // 文字  0 - OFF，1 - SIN，2 - Triangle，3 - Square
static float freq = 1.0e3f; // 频率


void GeneratorPanel_Repaint(void)
{
	// 1. 绘制洋红色的标题背景
	lcd_set_brush(0xff7bff);
	lcd_set_cursor(255, 184);
	lcd_fill_rect(60, 15);

	// 2. 绘制标题文字
	lcd_set_pen(0x000000);
	lcd_set_cursor(257, 197);
	lcd_print_string("Generato");

	// 3. 绘制面板背景
	lcd_set_brush(0xcccccc);
	lcd_set_cursor(255, 199);
	lcd_fill_rect(60, 35);

	// 4. 绘制第一个参数
	// 光标
	if(cursorPos == 0)
	{
	    lcd_set_brush(0x00ffff);
	    lcd_set_cursor(257, 202);
	    lcd_fill_rect(58, 10);
	}
	else
	{
	    lcd_set_brush(0xcccccc);
	}
	// 数字
	lcd_set_cursor(255, 212);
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
	    lcd_set_cursor(257, 212);
	    lcd_fill_rect(58, 10);
	}
	else
	{
	    lcd_set_brush(0xcccccc);
	}

	lcd_set_cursor(258, 222);
	lcd_set_pen(0x000000);
	lcd_print_float_si(freq, 6, "Hz");


}
