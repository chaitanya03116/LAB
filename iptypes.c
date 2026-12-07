
#include <stdio.h>

int main()
{
    int a, b, c, d;

    printf("Enter IP Address: ");
    scanf("%d.%d.%d.%d", &a, &b, &c, &d);

    // Validate IP address
    if(a < 0 || a > 255 ||
       b < 0 || b > 255 ||
       c < 0 || c > 255 ||
       d < 0 || d > 255)
    {
        printf("Invalid IP Address\n");
        return 0;
    }

    // Find IP Class
    if(a >= 1 && a <= 126)
        printf("Class: A\n");

    else if(a >= 128 && a <= 191)
        printf("Class: B\n");

    else if(a >= 192 && a <= 223)
        printf("Class: C\n");

    else if(a >= 224 && a <= 239)
        printf("Class: D\n");

    else if(a >= 240 && a <= 255)
        printf("Class: E\n");

    else
    {
        printf("Reserved or Special IP Address\n");
        return 0;
    }

    // Find IP Type
    if(a == 10 ||
       (a == 172 && b >= 16 && b <= 31) ||
       (a == 192 && b == 168))
    {
        printf("Type: Private IP Address\n");
    }
    else
    {
        printf("Type: Public/Non-private IP Address\n");
    }

    return 0;
}
