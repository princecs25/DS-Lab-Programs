/* Lab 9.1: Graph traversal using Breadth-First Search */
#include <stdio.h>
#include <stdlib.h>
#define MAX 20

int readInt(void)
{
    int x;
    if (scanf("%d", &x) != 1) exit(0);
    return x;
}

int main(void)
{
    int a[MAX][MAX], visited[MAX] = {0}, q[MAX];
    int n, i, j, s, v, front = 0, rear = 0;

    printf("Enter number of vertices (max %d): ", MAX);
    n = readInt();
    if (n < 1 || n > MAX) {
        printf("Invalid number of vertices\n");
        return 1;
    }
    printf("Enter adjacency matrix:\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            a[i][j] = readInt();

    printf("Enter starting vertex (1 to %d): ", n);
    s = readInt() - 1;
    if (s < 0 || s >= n) {
        printf("Invalid vertex\n");
        return 1;
    }

    q[rear++] = s;
    visited[s] = 1;
    printf("BFS traversal: ");
    while (front < rear) {
        v = q[front++];
        printf("%d ", v + 1);
        for (i = 0; i < n; i++)
            if (a[v][i] && !visited[i]) {
                visited[i] = 1;
                q[rear++] = i;
            }
    }
    printf("\n");

    for (i = 0; i < n; i++)
        if (!visited[i])
            printf("Vertex %d is not reachable\n", i + 1);
    return 0;
}
