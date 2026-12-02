/*
 * scale_panel.c
 *
 *  Created on: Dec 2, 2026
 *      Author: 14170
 */

#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd.h"
#include "lcd_task.h"
#include "scale_label.h"

static int cursorPos = -1;
extern EventGroupHandle_t xEventGroupForLCD;

// x轴缩放比列表
static const float xScaleList[] = {10.0e-6f, 20.0e-6f, 50.0e-6f, 100.0e-6f, 200.0e-6f, 500.0e-6f, 1.0e-3f, 2.0e-3f, 5.0e-3f, 10.0e-3f, 20.0e-3f, 50.0e-3f, 100.0e-3f, 200.0e-3f, 500.0e-3f};
// 列表的长度
static const int xScaleListLen = sizeof(xScaleList) / sizeof(float);
//当前挡位在列表中的位置
static int xScaleIndex = 5;  //xScaleList[5] = 500.0e-6, 即默认选中500us/格

// y轴缩放比列表
static const float yScaleList[] = {1.0e-3f, 2.0e-3f, 5.0e-3f, 10.0e-3f, 20.0e-3f, 50.0e-3f,100.0e-3f, 200.0e-3f, 500.0e-3f, 1.0f};
// 列表的长度
static const int yScaleListLen = sizeof(yScaleList) / sizeof(float);
//当前挡位在列表中的位置
static int yScaleIndex = 9;  //yScaleList[9] = 1.0，即默认选中1V/格

void ScalePanel_Repaint(void)
{
    // #1. 绘制标题背景
    lcd_set_brush(0xff7bff);
    lcd_set_cursor(260, 67);
    lcd_fill_rect(60, 35);

    // #2. 绘制标题文字
    lcd_set_pen(0x000000);
    lcd_set_cursor(275, 80);
    lcd_print_string("Scale");

    // #3. 绘制面板背景
    lcd_set_brush(0xcccccc);
    lcd_set_cursor(260, 82);
    lcd_fill_rect(60, 35);

    // #4. 绘制参数1 - 横向缩放比X
    // 光标
    if(cursorPos == 0)
    {
        lcd_set_brush(0x00ffff);
        lcd_set_cursor(274, 89);
        lcd_fill_rect(9, 11);
    }

    // 参数文字
    lcd_set_pen(0x000000);
    lcd_set_cursor(275, 98);
    lcd_print_string("x");

    // #5. 绘制参数2 - 纵向缩放比y
    // 光标
    if(cursorPos == 1)
    {
        lcd_set_brush(0x00ffff);
        lcd_set_cursor(294, 89);
        lcd_fill_rect(9, 11);
    }
    // 参数文字
    lcd_set_pen(0x000000);
    lcd_set_cursor(295, 98);
    lcd_print_string("y");
}

void ScalePanel_Select(void)
{
    if(cursorPos < 0)
    {
        cursorPos = 0; // 如果之前未选中，光标指向第一个参数
    }

    else
    {
        cursorPos = (cursorPos + 1) %2; // 否则在两个参数之间切换
    }

    // 触发缩放面板重绘
    xEventGroupSetBits(xEventGroupForLCD, SCALE_PANEL_REPAINT_BIT);
}

void ScalePanel_Deselect(void)
{
    // 如果面板本来就未选中，那么什么都不做
    if(cursorPos < 0) return;

    // 否则把cursorPos的值设置成负数
    cursorPos = -1;
    // 并触发缩放面板重绘
    xEventGroupSetBits(xEventGroupForLCD, SCALE_PANEL_REPAINT_BIT);
}

void ScalePanel_Adjust(int Direction)
{
    if(cursorPos < 0) return; // 如果未选中，按KEY_UP或KEY_DOWN无反应，直接返回

    if(cursorPos == 0) // 第一个参数被选中
    {
        xScaleIndex = xScaleIndex + Direction; // 切换x轴向缩放比
        // 限制缩放比索引范围，0 <= 索引 < 列表最大长度
        if(xScaleIndex < 0) { xScaleIndex = 0; }
        if(xScaleIndex >= xScaleListLen) {xScaleIndex = xScaleListLen; }
    }
    else // 第二个参数被选中
    {
        yScaleIndex = yScaleIndex + Direction; // 切换y轴向缩放比
        // 限制缩放比索引范围，0 <= 索引 < 列表最大长度
        if(yScaleIndex < 0) { yScaleIndex = 0; }
        if(yScaleIndex >= yScaleListLen) {yScaleIndex = yScaleListLen; }
    }

    xEventGroupSetBits(xEventGroupForLCD, SCALE_LABEL_REPAINT_BIT);

}

// 获取x轴向缩放比
float GetXScale(void)
{
	return xScaleList[xScaleIndex];
}

// 获取y轴向缩放比
float GetYScale(void)
{
	return yScaleList[yScaleIndex];
}



