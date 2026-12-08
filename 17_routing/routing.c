#include <stdio.h>

#define INF 1000000000
#define MAX_NODES 20

int main(void) {
    int n, mode, src;
    int cost[MAX_NODES][MAX_NODES];
    int dist[MAX_NODES];
    int visited[MAX_NODES] = {0};
    int parent[MAX_NODES];

    printf("Nodes (1-20): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_NODES) {
        return 1;
    }

    puts("Cost matrix (0 means no link; diagonal 0):");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (scanf("%d", &cost[i][j]) != 1 || cost[i][j] < 0 || cost[i][j] > 1000000) {
                return 1;
            }
        }
    }

    printf("Source (1-%d), mode (1=Dijkstra, 2=Bellman-Ford): ", n);
    if (scanf("%d %d", &src, &mode) != 2 || src < 1 || src > n || mode < 1 || mode > 2) {
        return 1;
    }
    src--;

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }
    dist[src] = 0;

    if (mode == 1) {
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
                    parent[v] = u;
                }
            }
        }
    } else {
        for (int pass = 0; pass < n - 1; pass++) {
            for (int u = 0; u < n; u++) {
                for (int v = 0; v < n; v++) {
                    if (dist[u] != INF && cost[u][v] > 0 && dist[u] + cost[u][v] < dist[v]) {
                        dist[v] = dist[u] + cost[u][v];
                        parent[v] = u;
                    }
                }
            }
        }
    }

    puts("Destination Cost Next-hop");
    for (int v = 0; v < n; v++) {
        if (dist[v] == INF) {
            printf("%d unreachable\n", v + 1);
            continue;
        }

        int next = v;
        while (parent[next] != -1 && parent[next] != src) {
            next = parent[next];
        }

        printf("%d %d %d\n", v + 1, dist[v], next + 1);
    }

    return 0;
}
