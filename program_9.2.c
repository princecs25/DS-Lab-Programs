/* Lab 9.2: Check whether an undirected graph is connected using DFS */
#include <stdio.h>
#include <stdlib.h>
#define MAX 20

int a[MAX][MAX], visited[MAX], n;

int readInt(void)
{
    int x;
    if (scanf("%d", &x) != 1) exit(0);
    return x;
}

void dfs(int v)
{
    int i;
    visited[v] = 1;
    printf("%d ", v + 1);
    for (i = 0; i < n; i++)
        if (a[v][i] && !visited[i])
            dfs(i);
}

int main(void)
{
    int i, j, connected = 1;

    printf("Enter number of vertices (max %d): ", MAX);
    n = readInt();
    if (n < 1 || n > MAX) {
        printf("Invalid number of vertices\n");
        return 1;
    }
    printf("Enter adjacency matrix (undirected graph):\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            a[i][j] = readInt();

    printf("DFS traversal from vertex 1: ");
    dfs(0);
    printf("\n");

    for (i = 0; i < n; i++)
        if (!visited[i])
            connected = 0;

    printf(connected ? "The graph is CONNECTED\n"
                     : "The graph is NOT connected\n");
    return 0;
}
