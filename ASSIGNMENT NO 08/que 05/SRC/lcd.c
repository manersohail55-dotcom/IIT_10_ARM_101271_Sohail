
#include "lcd.h"

extern I2C_HandleTypeDef hi2c1;

#define LCD_ADDRESS (0x27 << 1)

#define RS  0x01
#define EN  0x04
#define BL  0x08

static void lcd_write(uint8_t data)
{
    uint8_t value = data | BL;

    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDRESS,
                            &value, 1, HAL_MAX_DELAY);

    value |= EN;

    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDRESS,
                            &value, 1, HAL_MAX_DELAY);

    HAL_Delay(1);

    value &= ~EN;

    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDRESS,
                            &value, 1, HAL_MAX_DELAY);
}

void lcd_send_nibble(uint8_t nibble, uint8_t mode)
{
    uint8_t data = (nibble & 0xF0) | mode;
    lcd_write(data);
}

static void lcd_send(uint8_t data, uint8_t mode)
{
    lcd_send_nibble(data & 0xF0, mode);
    lcd_send_nibble((data << 4) & 0xF0, mode);
}

void lcd_send_cmd(char cmd)
{
    lcd_send((uint8_t)cmd, 0x00);

    if ((uint8_t)cmd == 0x01 ||
        (uint8_t)cmd == 0x02)
    {
        HAL_Delay(2);
    }
}

void lcd_send_data(char data)
{
    lcd_send((uint8_t)data, RS);
}

void lcd_send_string(char *str)
{
    while (*str)
    {
        lcd_send_data(*str);
        str++;
    }
}

void lcd_clear(void)
{
    lcd_send_cmd(0x01);
}

void lcd_init(void)
{
    HAL_Delay(50);

    lcd_write(0x30);
    HAL_Delay(5);

    lcd_write(0x30);
    HAL_Delay(1);

    lcd_write(0x30);
    HAL_Delay(1);

    lcd_write(0x20);
    HAL_Delay(1);

    lcd_send_cmd(0x28);
    lcd_send_cmd(0x0C);
    lcd_send_cmd(0x06);
    lcd_send_cmd(0x01);
}
/*
 * lcd.c
 *
 *  Created on: 29-Dec-2026
 *      Author: Prajol
 */


