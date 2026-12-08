
#include <stdio.h>
#include <string.h>

int main()
{
    int data[9] = {0};
    int code[20] = {0};
    int received[20] = {0};
    int n, r = 0, total;
    int i, j, k, pos;
    int syndrome = 0;
    char ch;

    printf("Enter an ASCII character: ");
    scanf(" %c", &ch);

    printf("Choose ASCII size (7 or 8 bits): ");
    scanf("%d", &n);

    if (n != 7 && n != 8)
    {
        printf("Invalid choice!\n");
        return 1;
    }

    // Find number of parity bits
    while ((1 << r) < n + r + 1)
        r++;

    total = n + r;

    // Convert character into binary data bits
    for (i = 1; i <= n; i++)
        data[i] = ((unsigned char)ch >> (n - i)) & 1;

    // Place data bits in non-parity positions
    j = 1;

    for (i = 1; i <= total; i++)
    {
        if ((i & (i - 1)) != 0)
        {
            code[i] = data[j++];
        }
    }

    // Calculate even parity bits
    for (i = 0; i < r; i++)
    {
        pos = 1 << i;

        for (j = 1; j <= total; j++)
        {
            if (j & pos)
                code[pos] ^= code[j];
        }
    }

    printf("\nGenerated Hamming Code: ");

    for (i = 1; i <= total; i++)
        printf("%d", code[i]);

    // Copy generated code
    for (i = 1; i <= total; i++)
        received[i] = code[i];

    printf("\nEnter error position (0 for no error): ");
    scanf("%d", &pos);

    if (pos >= 1 && pos <= total)
        received[pos] ^= 1;

    printf("\nReceived Code: ");

    for (i = 1; i <= total; i++)
        printf("%d", received[i]);

    // Calculate syndrome
    for (i = 0; i < r; i++)
    {
        int parity = 0;
        pos = 1 << i;

        for (j = 1; j <= total; j++)
        {
            if (j & pos)
                parity ^= received[j];
        }

        syndrome += parity * pos;
    }

    if (syndrome == 0)
    {
        printf("\nNo error detected.\n");
    }
    else if (syndrome <= total)
    {
        printf("\nError detected at position: %d\n", syndrome);

        received[syndrome] ^= 1;

        printf("Error corrected successfully!\n");
    }
    else
    {
        printf("\nInvalid syndrome. Error cannot be corrected.\n");
        return 1;
    }

    printf("Corrected Code: ");

    for (i = 1; i <= total; i++)
        printf("%d", received[i]);

    // Extract original data bits
    j = 1;
    unsigned char result = 0;

    for (i = 1; i <= total; i++)
    {
        if ((i & (i - 1)) != 0)
        {
            result = (result << 1) | received[i];
            j++;
        }
    }

    printf("\nRecovered ASCII Character: %c\n", result);

    return 0;
}
