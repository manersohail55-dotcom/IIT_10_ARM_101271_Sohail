/*
 * my_exti.c
 *
 *  Created on: 
 *      Author: kiran_z6dopa8
 */

#include"my_switch.h"
#include "my_led.h"
#include "my_exti.h"

volatile uint8_t press_count = 0;

void init_exti0_switch()
{
	//initialize PA0 as input switch
	switch_init();

	//initialize PA0 as EXTI0
	//enable clock in SYSCFG for EXTI0 -AHB2ENR
	RCC->APB2ENR |= BV(14);
	//configure EXTI0 to as falling edge trigger - FTSR
	EXTI->RTSR |= BV(0);
	EXTI->FTSR &= ~BV(0);

	EXTI->RTSR &= ~BV(0);
	EXTI->FTSR |= BV(0);

	//configure EXTI0 to as  PA0 pin -EXTICR1
	SYSCFG->EXTICR[0] &= ~ ( BV(0) | BV(1) | BV(2) | BV(3) );

	//enable EXTI0 interrupt -IMR
	EXTI->IMR |= BV(0);
	//enable EXTI0 interrupt in NVIC -ISER
	NVIC_ClearPendingIRQ(EXTI0_IRQn);
	NVIC_EnableIRQ(EXTI0_IRQn);

}

void EXTI0_IRQHandler(void)
{
    if (EXTI->PR & BV(0))
    {
        // Clear pending bit
        EXTI->PR = BV(0);

        // Increment counter
        press_count++;

        if (press_count == 1)
        {
            led_on_pin(GREEN_LED);
        }
        else if (press_count == 2)
        {
            led_on_pin(ORANGE_LED);
        }
        else if (press_count == 3)
        {
            led_on_pin(BLUE_LED);
        }
        else if (press_count == 4)
        {
            led_off_pin(GREEN_LED);
            led_off_pin(ORANGE_LED);
            led_off_pin(BLUE_LED);

            press_count = 0;
        }
    }
}
