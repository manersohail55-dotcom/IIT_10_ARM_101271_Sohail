
#include <stdio.h>

int main()
{
    int num, n, mask;

    printf("Enter a number: ");
    scanf("%d", &num);

    printf("Enter bit position: ");
    scanf("%d", &n);

    mask = 1 << n;

    // Check bit
    if(num & mask)
        printf("Bit is SET\n");
    else
        printf("Bit is CLEAR\n");

    // Set bit
    printf("After SET: %d\n", num | mask);

    // Clear bit
    printf("After CLEAR: %d\n", num & ~mask);

    // Toggle bit
    printf("After TOGGLE: %d\n", num ^ mask);

    return 0;
}
