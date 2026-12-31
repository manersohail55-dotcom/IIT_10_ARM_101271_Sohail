
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    int n, i, count = 0;

    if(argc != 2)
    {
        printf("Please enter a number");
        return 1;
    }

    n = atoi(argv[1]);

    printf("Decimal: %d\n", n);

    printf("Binary: ");

    for(i = 7; i >= 0; i--)
    {
        int bit = (n >> i) & 1;

        printf("%d", bit);

        if(bit == 1)
            count++;
    }

    printf("\nNumber of set bits: %d", count);

    return 0;
}
