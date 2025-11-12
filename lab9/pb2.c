#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define UNCOLORED 0
#define RED 1
#define BLUE 2

typedef struct {
    int n, m;
    int **a;
} Graf;

Graf initGraph(Graf g, int n) {
    int i;
    g.n = n;
    g.m = 0;
    g.a = (int**) malloc((n + 1) * sizeof(int*));
    for (i = 1; i <= n; i++) {
        g.a[i] = (int*) calloc((n + 1), sizeof(int));
    }
    return g;
}


bool isBipartite(Graf g) {
    int *color = (int*) calloc(g.n + 1, sizeof(int));
    int *queue = (int*) malloc((g.n + 1) * sizeof(int));
    int front, rear;

    for (int start = 1; start <= g.n; start++) {
        if (color[start] == UNCOLORED) {
            front = rear = 0;
            queue[rear++] = start;
            color[start] = RED;

            while (front < rear) {
                int node = queue[front++];
                for (int neighbor = 1; neighbor <= g.n; neighbor++) {
                    if (g.a[node][neighbor] == 1) {
                        if (color[neighbor] == UNCOLORED) {
                            color[neighbor] = (color[node] == RED) ? BLUE : RED;
                            queue[rear++] = neighbor;
                        } else if (color[neighbor] == color[node]) {
                            free(color);
                            free(queue);
                            return false; // Graful nu este bipartit
                        }
                    }
                }
            }
        }
    }

    free(color);
    free(queue);
    return true; // Graful este bipartit
}

int main() {
    Graf g;
    int n = 4;
    g = initGraph(g, n);

    //arcele
    g.a[1][2] = 1;
    g.a[2][1] = 1;
    g.a[2][3] = 1;
    g.a[3][2] = 1;
    g.a[3][4] = 1;
    g.a[4][3] = 1;
    g.a[4][1] = 1;
    g.a[1][4] = 1;

    if (isBipartite(g)) {
        printf("Graful este bipartit.\n");
    } else {
        printf("Graful nu este bipartit.\n");
    }

    for (int i = 1; i <= n; i++) {
        free(g.a[i]);
    }
    free(g.a);

    return 0;
}
