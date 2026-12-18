
#include <stdio.h>

int main()
{
    char ch;

    printf("Enter a character: ");
    scanf("%c", &ch);

    if((ch >= 'A' && ch <= 'Z') ||
       (ch >= 'a' && ch <= 'z'))
    {
        ch = ch ^ 32;

        printf("Converted character: %c", ch);
    }
    else
    {
        printf("Not an alphabet");
    }

    return 0;
}
