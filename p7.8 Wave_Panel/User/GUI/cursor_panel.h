/*
 * cursor_panel.h
 *
 *  Created on: Oct 26, 2026
 *      Author: liuyu
 */

#ifndef GUI_CURSOR_PANEL_H_
#define GUI_CURSOR_PANEL_H_

void CursorPanel_Repaint(void);
void CursorPanel_Select(void);
void CursorPanel_Deselect(void);
void CursorPanel_Adjust(int Direction);
int GetCursorX1(void);
int GetCursorX2(void);
int GetCursorY1(void);
int GetCursorY2(void);

#endif /* GUI_CURSOR_PANEL_H_ */
