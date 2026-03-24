#include <stdio.h>

void dijkstra(int n, int cost[10][10], int src) {
    int i, j, u;
    int dis[10], vis[10], min;

    for (i = 1; i <= n; i++) {
        dis[i] = cost[src][i];
        vis[i] = 0;
    }

    vis[src] = 1;
    dis[src] = 0;

    for (i = 1; i < n; i++) {
        min = 999;

        for (j = 1; j <= n; j++) {
            if (vis[j] == 0 && dis[j] < min) {
                min = dis[j];
                u = j;
            }
        }

        vis[u] = 1;

        for (j = 1; j <= n; j++) {
            if (vis[j] == 0 && (dis[u] + cost[u][j] < dis[j])) {
                dis[j] = dis[u] + cost[u][j];
            }
        }
    }

    printf("Shortest paths from node %d:\n", src);
    for (i = 1; i <= n; i++) {
        printf("%d -> %d = %d\n", src, i, dis[i]);
    }
}

int main() {
    int n, cost[10][10], i, j, src;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter cost matrix:\n");
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= n; j++) {
            scanf("%d", &cost[i][j]);

            if (cost[i][j] == 0 && i != j)
                cost[i][j] = 999;
        }
    }

    printf("Enter source node: ");
    scanf("%d", &src);

    dijkstra(n, cost, src);

    return 0;
}
