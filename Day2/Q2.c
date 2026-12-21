#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint32_t reg = 0x104A0FCA;
    uint32_t extracted_val;

    // Right shift by 19 and mask 6 bits (0x3F = 0b111111)
    extracted_val = (reg >> 19) & 0x3FU;

    printf("Extracted Value: 0x%X\n", extracted_val);

    return 0;
}

