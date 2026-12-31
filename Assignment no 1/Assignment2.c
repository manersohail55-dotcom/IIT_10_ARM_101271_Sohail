#include <stdio.h>

int countSetBits(int n)
{
    int count = 0;

    while(n > 0)
    {
        count = count + (n & 1);
        n = n >> 1;
    }

    return count;
}

int main()
{
    int n;

    printf("Enter an integer: ");
    scanf("%d", &n);

    printf("Total set bits = %d", countSetBits(n));

    return 0;
}
