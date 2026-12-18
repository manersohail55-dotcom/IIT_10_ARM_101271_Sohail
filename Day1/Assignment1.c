
#include <stdio.h>

int main()
{
    int n, i;

    printf("Enter an integer: ");
    scanf("%d", &n);

    printf("Binary representation: ");

    for(i = 31; i >= 0; i--)
    {
        printf("%d", (n >> i) & 1);
    }

    return 0;
}
