/*
 * waveform_panel.c
 *
 *  Created on: Oct 29, 2026
 *      Author: liuyu
 */

#include "lcd.h"
#include "scale_panel.h"
#include "cursor_panel.h"
#include "dmm.h"

void WaveformPanel_Repaint(void)
{
	WaveformParamTypeDef waveformParam = {0};

	waveformParam.XScale = GetXScale();
	waveformParam.YScale = GetYScale();
	waveformParam.CursorX1Pct = GetCursorX1();
	waveformParam.CursorX2Pct = GetCursorX2();
	waveformParam.CursorY1Pct = GetCursorY1();
	waveformParam.CursorY2Pct = GetCursorY2();

	waveformParam.Trigger = DMM_GetData().Trigger;

	lcd_draw_waveform(&waveformParam);
}
