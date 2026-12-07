#include <stdio.h>

#define MAX 20

int a[MAX][MAX], visited[MAX], q[MAX];
int n, front = 0, rear = -1;

void bfs(int v) {
    int i;
    visited[v] = 1;
    q[++rear] = v;

    while (front <= rear) {
        v = q[front++];
        printf("%d ", v);

        for (i = 0; i < n; i++) {
            if (a[v][i] == 1 && visited[i] == 0) {
                visited[i] = 1;
                q[++rear] = i;
            }
        }
    }
}

int main() {
    int i, j, start;

    printf("Enter the number of vertices (max %d): ", MAX);
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid number of vertices.\n");
        return 1;
    }

    printf("Enter the adjacency matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            scanf("%d", &a[i][j]);
        }
    }

    for (i = 0; i < n; i++) {
        visited[i] = 0;
    }

    printf("Enter the starting vertex (0 to %d): ", n - 1);
    if (scanf("%d", &start) != 1 || start < 0 || start >= n) {
        printf("Invalid starting vertex.\n");
        return 1;
    }

    printf("BFS traversal: ");
    bfs(start);
    printf("\n");

    for (i = 0; i < n; i++) {
        if (visited[i] == 0) {
            printf("Vertex %d is not reachable from %d\n", i, start);
        }
    }

    return 0;
}
