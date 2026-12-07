#include <stdio.h>

int main()
{
    int a[12] = {0};
    int i, p1, p2, p4, p8;

    printf("Enter 7 data bits:\n");

    for(i = 1; i <= 11; i++)
    {
        if(i != 1 && i != 2 &&
           i != 4 && i != 8)
        {
            scanf("%d", &a[i]);
        }
    }

    // Calculate parity bits
    a[1] = a[3] ^ a[5] ^ a[7] ^ a[9] ^ a[11];

    a[2] = a[3] ^ a[6] ^ a[7] ^ a[10] ^ a[11];

    a[4] = a[5] ^ a[6] ^ a[7];

    a[8] = a[9] ^ a[10] ^ a[11];

    printf("Hamming Code: ");

    for(i = 1; i <= 11; i++)
        printf("%d", a[i]);

    printf("\n");

    // Introduce an error
    printf("Enter error position (0 for no error): ");
    scanf("%d", &i);

    if(i >= 1 && i <= 11)
        a[i] = a[i] ^ 1;

    // Calculate syndrome
    p1 = a[1] ^ a[3] ^ a[5] ^ a[7] ^ a[9] ^ a[11];

    p2 = a[2] ^ a[3] ^ a[6] ^ a[7] ^ a[10] ^ a[11];

    p4 = a[4] ^ a[5] ^ a[6] ^ a[7];

    p8 = a[8] ^ a[9] ^ a[10] ^ a[11];

    int error = p1 + 2*p2 + 4*p4 + 8*p8;

    if(error != 0)
    {
        printf("Error at position: %d\n", error);

        a[error] = a[error] ^ 1;

        printf("Corrected Code: ");

        for(i = 1; i <= 11; i++)
            printf("%d", a[i]);
    }
    else
    {
        printf("No Error Detected\n");
    }

    return 0;
}