#include <stdio.h>

int parent[10];


void prims(int n, int a[10][10])
{
    int i, j;
    int visited[10];
    int min, u, v;
    int cost = 0, e = 0;

    for (i = 0; i < n; i++)
        visited[i] = 0;

    visited[0] = 1;

    printf("\n--- Prim's Algorithm ---\n");
    printf("Spanning Tree Edges:\n");

    while (e < n - 1)
    {
        min = 999;
        u = -1; v = -1;

        for (i = 0; i < n; i++) {
            if (visited[i] == 1) {
                for (j = 0; j < n; j++) {
                    if (visited[j] == 0 && a[i][j] != 0 && a[i][j] < min) {
                        min = a[i][j];
                        u = i;
                        v = j;
                    }
                }
            }
        }

        cost += min;
        e++;
        visited[v] = 1;
        printf("  Edge %d -> %d  Weight: %d\n", u, v, min);
    }

    printf("Total MST Cost: %d\n", cost);
}


int khl(int x)
{
    if (parent[x] != x)
        parent[x] = khl(parent[x]);
    return parent[x];
}

void unionSets(int x, int y)
{
    parent[khl(x)] = khl(y);
}

void kruskal(int n, int a[10][10])
{
    int i, j, k;
    int u, v, w;
    int cost = 0, e = 0;

    int edges[100][3];
    int edgeCount = 0;

    for (i = 0; i < n; i++)
        for (j = i + 1; j < n; j++)
            if (a[i][j] != 0) {
                edges[edgeCount][0] = a[i][j];
                edges[edgeCount][1] = i;
                edges[edgeCount][2] = j;
                edgeCount++;
            }


    int temp[3];
    for (i = 0; i < edgeCount - 1; i++)
        for (j = 0; j < edgeCount - i - 1; j++)
            if (edges[j][0] > edges[j+1][0]) {
                for (k = 0; k < 3; k++) {
                    temp[k]       = edges[j][k];
                    edges[j][k]   = edges[j+1][k];
                    edges[j+1][k] = temp[k];
                }
            }


    for (i = 0; i < n; i++)
        parent[i] = i;

    printf("\n--- Kruskal's Algorithm ---\n");
    printf("Spanning Tree Edges:\n");

    for (i = 0; i < edgeCount && e < n - 1; i++)
    {
        w = edges[i][0];
        u = edges[i][1];
        v = edges[i][2];

        if (khl(u) != khl(v)) {
            unionSets(u, v);
            cost += w;
            e++;
            printf("  Edge %d -> %d  Weight: %d\n", u, v, w);
        }
        else {
            printf("  Edge %d -> %d  Skipped (forms cycle)\n", u, v);
        }
    }

    printf("Total MST Cost: %d\n", cost);
}


int main()
{
    int n;
    printf("Enter the number of vertices: ");
    scanf("%d", &n);

    int a[10][10];
    printf("Enter the adjacency matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &a[i][j]);

    prims(n, a);
    kruskal(n, a);

    return 0;
}
