
#include "my_switch.h"
#include "my_led.h"
#include "my_exti.h"

// Global volatile counter
volatile uint32_t press_count = 0;

void init_exti0_switch(void)
{
    // Initialize PA0 as input switch
    switch_init();

    // Enable SYSCFG clock
    RCC->APB2ENR |= BV(14);

    // Connect EXTI0 to PA0
    SYSCFG->EXTICR[0] &= ~(0xFU);

    // Configure rising edge trigger
    EXTI->RTSR |= BV(0);
    EXTI->FTSR &= ~BV(0);

    // Clear pending bit
    EXTI->PR = BV(0);

    // Enable EXTI0 interrupt
    EXTI->IMR |= BV(0);

    // Enable EXTI0 in NVIC
    NVIC_ClearPendingIRQ(EXTI0_IRQn);
    NVIC_EnableIRQ(EXTI0_IRQn);
}

void EXTI0_IRQHandler(void)
{
    if (EXTI->PR & BV(0))
    {
        // Clear pending bit
        EXTI->PR = BV(0);

        // Increment press counter
        press_count++;

        // Check for every 3 presses
        if (press_count >= 3)
        {
            // Toggle Red LED (PD14)
            GPIOD->ODR ^= BV(14);

            // Reset counter
            press_count = 0;
        }
    }
}

