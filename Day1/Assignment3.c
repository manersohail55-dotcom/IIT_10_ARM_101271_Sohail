
#include <stdio.h>

void checkEvenOdd(int n)
{
    if(n & 1)
    {
        printf("Odd Number");
    }
    else
    {
        printf("Even Number");
    }
}

int main()
{
    int n;

    printf("Enter an integer: ");
    scanf("%d", &n);

    checkEvenOdd(n);

    return 0;
}
