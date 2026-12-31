#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint32_t reg = 0x104A0000;

    printf("Original Register Value: 0x%08X\n", reg);

    
    reg &= ~(0xFFU << 8);

    reg |= (0x52U << 8);

    printf("Modified Register Value: 0x%08X\n", reg);

    return 0;
}
