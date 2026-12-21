#include <stdio.h>
#include <stdint.h>

#define DEMCR           (*((volatile uint32_t*)0xE000EDFCU))
#define ITM_TRACE_EN    (*((volatile uint32_t*)0xE0000E00U))
#define ITM_STIMULUS_P0 (*((volatile uint32_t*)0xE0000000U))

void ITM_SendChar(uint8_t ch) {
    
    DEMCR |= (1U << 24);
   
    ITM_TRACE_EN |= (1U << 0);

  
    while (!(ITM_STIMULUS_P0 & 1U));

    ITM_STIMULUS_P0 = ch;
}

int _write(int file, char *ptr, int len) {
    (void)file;
    for (int i = 0; i < len; i++) {
        ITM_SendChar((uint8_t)*ptr++);
    }
    return len;
}

int main(void) {
    printf("Hello STM32!\n");
    printf("Hello DKTE!!!\n");
    printf("Welcome to ARM Internship!\n");

    while (1) {
        
    }
}
