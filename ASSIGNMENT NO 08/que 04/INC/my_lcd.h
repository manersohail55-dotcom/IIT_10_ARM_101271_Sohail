
#ifndef LCD16X2_I2C_H_
#define LCD16X2_I2C_H_

#include "main.h"
#include <stdbool.h>
#include <stdint.h>

/* LCD commands */
#define LCD_CLEARDISPLAY    0x01  // Clear display and move cursor to first position
#define LCD_ENTRYMODESET    0x04  // Configure cursor movement direction
#define LCD_DISPLAYCONTROL  0x08  // Control display, cursor and blinking
#define LCD_FUNCTIONSET     0x20  // Configure LCD mode (4-bit/8-bit, lines, font)
#define LCD_SETDDRAMADDR    0x80  // Set cursor position using DDRAM address

/* Entry mode & display control */
#define LCD_ENTRY_ID     0x02  // Cursor moves right after displaying a character
#define LCD_DISPLAY_D    0x04  // Turn LCD display ON
#define LCD_FUNCTION_N   0x08  // Select 2-line LCD mode
#define LCD_CMD          0x0D

/* PCF8574 control bits */
#define LCD_RS       (1 << 0)  // P0: Select command or data mode
#define LCD_EN       (1 << 2)  // P2: Enable signal for LCD
#define LCD_BK_LIGHT (1 << 3)  // P3: Control LCD backlight

/* I2C slave addresses */
#define LCD_I2C_SLAVE_ADDRESS_0  0x4E
#define LCD_I2C_SLAVE_ADDRESS_1  0x7E

/* LCD API */
void lcd16x2_i2c_sendCommand(uint8_t command);
HAL_StatusTypeDef lcd_i2c_send_nibble(uint8_t nibble_with_flags);
bool lcd16x2_i2c_init(I2C_HandleTypeDef *pI2cHandle);

void lcd16x2_i2c_setCursor(uint8_t row, uint8_t col);
void lcd16x2_i2c_clear(void);
void lcd16x2_i2c_1stLine(void);


void lcd16x2_i2c_printf(const char* str);

void print_first_line(char *message);
void print_second_line(char *message);


#endif /* LCD16X2_I2C_H_ */
