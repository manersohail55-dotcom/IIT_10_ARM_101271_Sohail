
#include <stdio.h>

void checkPower(int n)
{
    if(n > 0 && (n & (n - 1)) == 0)
    {
        printf("Power of 2");
    }
    else
    {
        printf("Not a Power of 2");
    }
}

int main()
{
    int n;

    printf("Enter an integer: ");
    scanf("%d", &n);

    checkPower(n);

    return 0;
}
