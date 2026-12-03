
#include <stdio.h>
#include <string.h>

#define N 6

// List of Cities
char cities[N][20] = {
    "Jaipur", "Delhi", "Agra",
    "Chandigarh", "Lucknow", "Shimla"
};

// Graph using Adjacency Matrix
int graph[N][N] = {
    {0, 1, 1, 0, 0, 0},
    {1, 0, 0, 1, 1, 0},
    {1, 0, 0, 0, 1, 0},
    {0, 1, 0, 0, 0, 1},
    {0, 1, 1, 0, 0, 0},
    {0, 0, 0, 1, 0, 0}
};

// Breadth First Search
void BFS(int start, int end)
{
    int queue[N], visited[N] = {0};
    int parent[N], front = 0, rear = 0;

    for (int i = 0; i < N; i++)
        parent[i] = -1;

    queue[rear++] = start;
    visited[start] = 1;

    while (front < rear)
    {
        int current = queue[front++];

        if (current == end)
            break;

        for (int i = 0; i < N; i++)
        {
            if (graph[current][i] && !visited[i])
            {
                visited[i] = 1;
                parent[i] = current;
                queue[rear++] = i;
            }
        }
    }

    if (!visited[end])
    {
        printf("\nNo route found using BFS.\n");
        return;
    }

    int path[N], count = 0;

    for (int i = end; i != -1; i = parent[i])
        path[count++] = i;

    printf("\nBFS Route: ");

    for (int i = count - 1; i >= 0; i--)
    {
        printf("%s", cities[path[i]]);
        if (i > 0)
            printf(" -> ");
    }

    printf("\n");
}

// Depth First Search
int DFS(int current, int end, int visited[],
        int path[], int depth)
{
    visited[current] = 1;
    path[depth] = current;

    if (current == end)
    {
        printf("\nDFS Route: ");

        for (int i = 0; i <= depth; i++)
        {
            printf("%s", cities[path[i]]);

            if (i < depth)
                printf(" -> ");
        }

        printf("\n");
        return 1;
    }

    for (int i = 0; i < N; i++)
    {
        if (graph[current][i] && !visited[i])
        {
            if (DFS(i, end, visited, path, depth + 1))
                return 1;
        }
    }

    return 0;
}

// Main Function
int main()
{
    int start = -1, end = -1;
    char source[20], destination[20];

    printf("====================================\n");
    printf("      CITY ROUTE FINDING SYSTEM\n");
    printf("====================================\n");

    printf("\nAvailable Cities:\n");

    for (int i = 0; i < N; i++)
        printf("%d. %s\n", i + 1, cities[i]);

    printf("\nEnter Starting City: ");
    scanf("%19s", source);

    printf("Enter Destination City: ");
    scanf("%19s", destination);

    for (int i = 0; i < N; i++)
    {
        if (strcmp(source, cities[i]) == 0)
            start = i;

        if (strcmp(destination, cities[i]) == 0)
            end = i;
    }

    if (start == -1 || end == -1)
    {
        printf("\nInvalid City Name!\n");
        return 0;
    }

    BFS(start, end);

    int visited[N] = {0};
    int path[N];

    if (!DFS(start, end, visited, path, 0))
        printf("\nNo route found using DFS.\n");

    printf("\n====================================\n");
    printf("          PROGRAM ENDED\n");
    printf("====================================\n");

    return 0;
}

