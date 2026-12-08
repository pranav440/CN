#include <stdio.h>

#define MAX_HOPS 16

int main(void) {
    int n, src;
    int adj[20][20];
    int hops[20];

    printf("Nodes (1-20): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 20) {
        return 1;
    }

    puts("Cost matrix (0=no link):");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (scanf("%d", &adj[i][j]) != 1 || adj[i][j] < 0 || adj[i][j] > 1000) {
                return 1;
            }
        }
    }

    printf("Source (0-based): ");
    if (scanf("%d", &src) != 1 || src < 0 || src >= n) {
        return 1;
    }

    for (int i = 0; i < n; i++) {
        hops[i] = MAX_HOPS;
    }
    hops[src] = 0;

    for (int pass = 0; pass < n - 1; pass++) {
        for (int u = 0; u < n; u++) {
            for (int v = 0; v < n; v++) {
                if (adj[u][v] > 0 && hops[u] + 1 < hops[v]) {
                    hops[v] = hops[u] + 1;
                }
            }
        }
    }

    for (int i = 0; i < n; i++) {
        if (hops[i] == MAX_HOPS) {
            printf("%d: unreachable\n", i);
        } else {
            printf("%d: %d\n", i, hops[i]);
        }
    }

    return 0;
}
