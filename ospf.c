
#include <stdio.h>

#define N 5
#define INF 999

int main()
{
    int graph[N][N] = {
        {0, 2, 0, 6, 0},
        {2, 0, 3, 8, 5},
        {0, 3, 0, 0, 7},
        {6, 8, 0, 0, 9},
        {0, 5, 7, 9, 0}
    };

    int dist[N], visited[N] = {0};
    int i, j, count, min, u, source;

    printf("Enter source router (0-4): ");
    scanf("%d", &source);

    // Initialize shortest distances
    for (i = 0; i < N; i++)
    {
        if (graph[source][i] == 0 && i != source)
            dist[i] = INF;
        else
            dist[i] = graph[source][i];
    }

    dist[source] = 0;

    // Run Shortest Path First algorithm
    for (count = 0; count < N; count++)
    {
        min = INF;
        u = -1;

        for (i = 0; i < N; i++)
        {
            if (!visited[i] && dist[i] < min)
            {
                min = dist[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        visited[u] = 1;

        for (j = 0; j < N; j++)
        {
            if (!visited[j] && graph[u][j] != 0 &&
                dist[u] + graph[u][j] < dist[j])
            {
                dist[j] = dist[u] + graph[u][j];
            }
        }
    }

    printf("\nOSPF Routing Table\n");
    printf("Source Router: %d\n", source);
    printf("Destination\tOSPF Cost\n");

    for (i = 0; i < N; i++)
    {
        printf("%d\t\t", i);

        if (dist[i] == INF)
            printf("Unreachable\n");
        else
            printf("%d\n", dist[i]);
    }

    return 0;
}
