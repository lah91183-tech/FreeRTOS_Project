/*
 * pwr_label.c
 *
 *  Created on: Nov 30, 2026
 *      Author: 14170
 */

#include "lcd.h"
#include "dmm.h"

void PwrLabel_Repaint(void)
{

    lcd_set_brush(0xcccccc);
    lcd_set_cursor(6, 215);
    lcd_fill_rect(90, 15);


    lcd_set_cursor(15, 227);
    lcd_set_pen(0x000000);
    lcd_print_string("Pwr: ");


    float Vpwr = DMM_GetData().Vpwr;

    lcd_print_float_si(Vpwr, 5, "V");
}

