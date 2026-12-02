/*
 * lcd_task.h
 *
 *  Created on: Aug 7, 2026
 *      Author: liuyu
 */

#ifndef TASK_LCD_TASK_H_
#define TASK_LCD_TASK_H_

#include "event_groups.h"

#define DMM_LABEL_REPAINT_BIT  ((EventBits_t)(0x01 << 0))//数字万用表
#define PWR_LABEL_REPAINT_BIT  ((EventBits_t)(0x01 << 1))//稳压电源
#define GEN_PANEL_REPAINT_BIT  ((EventBits_t)(0x01 << 2))//信号发生器
#define RUN_MODE_PANEL_REPAINT_BIT ((EventBits_t)(0x01 << 3))//运行模式
#define SCALE_PANEL_REPAINT_BIT ((EventBits_t)(0x01 << 4))//缩放面板
#define SCALE_LABEL_REPAINT_BIT ((EventBits_t)(0x01 << 5))//缩放标签
#define CURSOR_PANEL_REPAINT_BIT ((EventBits_t)(0x01 << 6))//游标面板
#define WAVEFORM_PANEL_REPAINT_BIT ((EventBits_t)(0x01 << 7))//波形面板
#define CURSOR_LABEL_REPAINT_BIT ((EventBits_t)(0x01 << 8))//游标标签
#define ALL_REPAINT_BITS (DMM_LABEL_REPAINT_BIT|PWR_LABEL_REPAINT_BIT|GEN_PANEL_REPAINT_BIT | RUN_MODE_PANEL_REPAINT_BIT | SCALE_PANEL_REPAINT_BIT | SCALE_LABEL_REPAINT_BIT | CURSOR_PANEL_REPAINT_BIT | WAVEFORM_PANEL_REPAINT_BIT | CURSOR_LABEL_REPAINT_BIT)

void LCDTask_Init(void);
void vLCDTask(void *pvParameters);

#endif /* TASK_LCD_TASK_H_ */
