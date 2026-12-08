#include <stdio.h>

#define INF 99999

int main(void) {
    int n, src;
    int cost[20][20];
    int dist[20];
    int visited[20] = {0};

    printf("Nodes (1-20): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 20) {
        return 1;
    }

    puts("Cost matrix (0=no link):");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (scanf("%d", &cost[i][j]) != 1 || cost[i][j] < 0 || cost[i][j] > 1000) {
                return 1;
            }
        }
    }

    printf("Source (0-based): ");
    if (scanf("%d", &src) != 1 || src < 0 || src >= n) {
        return 1;
    }

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
    }
    dist[src] = 0;

    for (int step = 0; step < n; step++) {
        int u = -1;

        for (int i = 0; i < n; i++) {
            if (!visited[i] && (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }

        if (u == -1 || dist[u] == INF) {
            break;
        }

        visited[u] = 1;

        for (int v = 0; v < n; v++) {
            if (cost[u][v] > 0 && dist[u] + cost[u][v] < dist[v]) {
                dist[v] = dist[u] + cost[u][v];
            }
        }
    }

    for (int i = 0; i < n; i++) {
        if (dist[i] == INF) {
            printf("%d: unreachable\n", i);
        } else {
            printf("%d: %d\n", i, dist[i]);
        }
    }

    return 0;
}
