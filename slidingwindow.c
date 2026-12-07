
#include <stdio.h>

int main()
{
    int n, window, choice;
    int lost, i, base, end;

    printf("SLIDING WINDOW PROTOCOL\n");

    printf("\nEnter total number of frames: ");
    scanf("%d", &n);

    printf("Enter window size: ");
    scanf("%d", &window);

    if (n <= 0 || window <= 0 || window > n)
    {
        printf("Invalid input!\n");
        return 0;
    }

    printf("\n1. Go-Back-N\n");
    printf("2. Selective Repeat\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    printf("\nEnter frame number to simulate loss (0 for no loss): ");
    scanf("%d", &lost);

    if (lost < 0 || lost > n)
    {
        printf("Invalid lost frame number!\n");
        return 0;
    }

    if (choice == 1)
    {
        printf("\n--- GO-BACK-N PROTOCOL ---\n");

        base = 1;

        while (base <= n)
        {
            end = base + window - 1;

            if (end > n)
                end = n;

            printf("\nSender sends frames: ");

            for (i = base; i <= end; i++)
                printf("%d ", i);

            printf("\n");

            if (lost >= base && lost <= end)
            {
                printf("\nFrame %d is lost!\n", lost);

                for (i = base; i < lost; i++)
                    printf("Receiver accepts Frame %d\n", i);

                for (i = lost + 1; i <= end; i++)
                    printf("Receiver discards Frame %d (out of order)\n", i);

                printf("\nTimeout occurred!\n");

                printf("Sender retransmits frames from %d to %d\n",
                       lost, end);

                for (i = lost; i <= end; i++)
                {
                    printf("Receiver accepts Frame %d\n", i);
                    printf("ACK %d sent\n", i);
                }

                lost = 0;
            }
            else
            {
                for (i = base; i <= end; i++)
                {
                    printf("Receiver accepts Frame %d\n", i);
                    printf("ACK %d sent\n", i);
                }
            }

            base = end + 1;
        }

        printf("\nAll frames transmitted successfully!\n");
    }

    else if (choice == 2)
    {
        printf("\n--- SELECTIVE REPEAT PROTOCOL ---\n");

        base = 1;

        while (base <= n)
        {
            end = base + window - 1;

            if (end > n)
                end = n;

            printf("\nSender sends frames: ");

            for (i = base; i <= end; i++)
                printf("%d ", i);

            printf("\n");

            for (i = base; i <= end; i++)
            {
                if (i == lost)
                {
                    printf("\nFrame %d is lost!\n", i);
                    printf("No ACK received for Frame %d\n", i);
                }
                else
                {
                    printf("Receiver accepts/buffers Frame %d\n", i);
                    printf("ACK %d sent\n", i);
                }
            }

            if (lost >= base && lost <= end)
            {
                printf("\nTimeout for Frame %d!\n", lost);

                printf("Sender retransmits only Frame %d\n", lost);

                printf("Receiver accepts Frame %d\n", lost);
                printf("ACK %d sent\n", lost);

                lost = 0;
            }

            base = end + 1;
        }

        printf("\nAll frames transmitted successfully!\n");
    }

    else
    {
        printf("\nInvalid choice!\n");
    }

    return 0;
}
