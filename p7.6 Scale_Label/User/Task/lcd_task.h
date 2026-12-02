/*
 * lcd_task.h
 *
 *  Created on: Aug 7, 2026
 *      Author: liuyu
 */

#ifndef TASK_LCD_TASK_H_
#define TASK_LCD_TASK_H_

#include "event_groups.h"

#define DMM_LABEL_REPAINT_BIT ((EventBits_t)(0x01 << 0))  //数字万用表标签是最右边的比特位
#define PWR_LABEL_REPAINT_BIT ((EventBits_t)(0x01 << 1))  //稳压电源标签比特位
#define GEN_PANEL_REPAINT_BIT ((EventBits_t)(0x01 << 2))  //信号发生器标签比特位
#define RUN_MODE_PANEL_REPAINT_BIT ((EventBits_t)(0x01 << 3))  //运行模式面板比特位
#define SCALE_PANEL_REPAINT_BIT ((EventBits_t)(0x01 << 4))  //缩放面板比特位
#define SCALE_LABEL_REPAINT_BIT ((EventBits_t)(0x01 << 5))  //缩放标签比特位
//全部比特位
#define ALL_REPAINT_BITS (DMM_LABEL_REPAINT_BIT | PWR_LABEL_REPAINT_BIT | GEN_PANEL_REPAINT_BIT | RUN_MODE_PANEL_REPAINT_BIT | SCALE_PANEL_REPAINT_BIT | SCALE_LABEL_REPAINT_BIT)

void LCDTask_Init(void);
void vLCDTask(void *pvParameters);

#endif /* TASK_LCD_TASK_H_ */
