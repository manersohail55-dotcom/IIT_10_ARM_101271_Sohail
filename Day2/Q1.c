#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint32_t reg = 0x1234ABCD;
    
    printf("Original Register Value: 0x%08X\n", reg);
    
    // Clear bits 8 to 11 (4 bits -> mask 0xF shifted left by 8)
    reg &= ~(0xFU << 8);
    
    printf("Modified Register Value: 0x%08X\n", reg);
    
    return 0;
}


