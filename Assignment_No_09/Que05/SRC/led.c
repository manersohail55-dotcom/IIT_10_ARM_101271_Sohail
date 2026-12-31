/*
 * led.c
 *
 *  Created on: 30-Dec-2026
 *      Author: HP
 */

#include "led.h"

/* Red LED - PD14 */

void LED_Red(GPIO_PinState state)
{
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, state);
}

/* Green LED - PD12 */

void LED_Green(GPIO_PinState state)
{
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12, state);
}
