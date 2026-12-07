
#include <stdio.h>

#define N 4
#define INF 999

int main()
{
    int cost[N][N] = {
        {0, 1, INF, 7},
        {1, 0, 2, INF},
        {INF, 2, 0, 1},
        {7, INF, 1, 0}
    };

    int dist[N][N], next[N][N];
    int i, j, k, changed;

    // Initialize routing tables
    for (i = 0; i < N; i++)
    {
        for (j = 0; j < N; j++)
        {
            dist[i][j] = cost[i][j];

            if (i == j)
                next[i][j] = i;
            else if (cost[i][j] != INF)
                next[i][j] = j;
            else
                next[i][j] = -1;
        }
    }

    // Distance Vector updates
    do
    {
        changed = 0;

        for (i = 0; i < N; i++)
        {
            for (j = 0; j < N; j++)
            {
                for (k = 0; k < N; k++)
                {
                    if (dist[i][k] != INF &&
                        dist[k][j] != INF &&
                        dist[i][k] + dist[k][j] < dist[i][j])
                    {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        next[i][j] = next[i][k];
                        changed = 1;
                    }
                }
            }
        }

    } while (changed);

    // Display routing tables
    for (i = 0; i < N; i++)
    {
        printf("\nRouting table for Router %d\n", i);
        printf("Destination\tCost\tNext Hop\n");

        for (j = 0; j < N; j++)
        {
            printf("%d\t\t", j);

            if (dist[i][j] == INF)
                printf("INF\t");
            else
                printf("%d\t", dist[i][j]);

            if (next[i][j] == -1)
                printf("-\n");
            else
                printf("%d\n", next[i][j]);
        }
    }

    return 0;
}
