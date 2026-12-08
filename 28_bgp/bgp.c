#include <stdio.h>

int main(void) {
    int own_as, routes, len, asn;
    int best_len = 101;
    int best_path[100];
    int path[100];

    printf("Enter own AS and number of routes: ");
    if (scanf("%d %d", &own_as, &routes) != 2 || routes < 1) {
        return 1;
    }

    for (int i = 0; i < routes; i++) {
        int has_loop = 0;

        printf("Enter AS path length and AS numbers: ");
        if (scanf("%d", &len) != 1 || len < 1 || len > 100) {
            return 1;
        }

        for (int j = 0; j < len; j++) {
            if (scanf("%d", &asn) != 1) {
                return 1;
            }
            path[j] = asn;
            if (asn == own_as) {
                has_loop = 1;
            }
        }

        if (has_loop) {
            puts("Rejected: AS loop");
        } else if (len < best_len) {
            best_len = len;
            for (int j = 0; j < len; j++) {
                best_path[j] = path[j];
            }
        }
    }

    if (best_len == 101) {
        puts("No valid route");
    } else {
        printf("Selected AS_PATH: ");
        for (int j = 0; j < best_len; j++) {
            printf("%d ", best_path[j]);
        }
        printf("\n");
    }

    return 0;
}
