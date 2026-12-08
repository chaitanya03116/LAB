
#include <stdio.h>
#include <string.h>

int main()
{
    char data[100], generator[30];
    char temp[130], codeword[130], received[130];
    int i, j, n, g, error, remainder = 0;

    printf("Enter binary data: ");
    scanf("%99s", data);

    printf("Enter generator polynomial in binary: ");
    scanf("%29s", generator);

    n = strlen(data);
    g = strlen(generator);

    if (g < 2)
    {
        printf("Invalid generator!\n");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        if (data[i] != '0' && data[i] != '1')
        {
            printf("Data must contain only 0 and 1.\n");
            return 1;
        }
    }

    for (i = 0; i < g; i++)
    {
        if (generator[i] != '0' && generator[i] != '1')
        {
            printf("Generator must contain only 0 and 1.\n");
            return 1;
        }
    }

    if (generator[0] != '1')
    {
        printf("Generator must start with 1.\n");
        return 1;
    }

    // Append zeros to data
    strcpy(temp, data);

    for (i = 0; i < g - 1; i++)
        temp[n + i] = '0';

    temp[n + g - 1] = '\0';

    // Perform modulo-2 division
    for (i = 0; i < n; i++)
    {
        if (temp[i] == '1')
        {
            for (j = 0; j < g; j++)
            {
                temp[i + j] =
                    (temp[i + j] == generator[j]) ? '0' : '1';
            }
        }
    }

    // Append CRC remainder to original data
    strcpy(codeword, data);
    strncat(codeword, temp + n, g - 1);

    printf("\nCRC Remainder: %s", temp + n);
    printf("\nTransmitted Codeword: %s\n", codeword);

    // Copy codeword for receiving
    strcpy(received, codeword);

    printf("\nEnter error position (0 for no error): ");
    scanf("%d", &error);

    if (error >= 1 && error <= strlen(received))
    {
        received[error - 1] =
            (received[error - 1] == '0') ? '1' : '0';
    }

    printf("\nReceived Data: %s\n", received);

    // Check received data using CRC
    strcpy(temp, received);

    for (i = 0; i <= strlen(received) - g; i++)
    {
        if (temp[i] == '1')
        {
            for (j = 0; j < g; j++)
            {
                temp[i + j] =
                    (temp[i + j] == generator[j]) ? '0' : '1';
            }
        }
    }

    for (i = strlen(received) - g + 1;
         i < strlen(received); i++)
    {
        if (temp[i] == '1')
            remainder = 1;
    }

    if (remainder == 0)
        printf("No error detected.\n");
    else
        printf("Error detected in received data!\n");

    return 0;
}
