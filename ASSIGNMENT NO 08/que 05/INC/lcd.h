
#ifndef LCD_H
#define LCD_H

#include "main.h"

void lcd_init(void);
void lcd_send_cmd(char cmd);
void lcd_send_data(char data);
void lcd_send_string(char *str);
void lcd_clear(void);
void lcd_send_nibble(uint8_t nibble, uint8_t mode);

#endif
