#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_NODES 100

int graf[MAX_NODES][MAX_NODES];
int n;

int bfs(int start, int end) {
    int dist[MAX_NODES];
    int queue[MAX_NODES], front = 0, rear = 0;

    for (int i = 0; i < n; i++) {
        dist[i] = INT_MAX;
    }

    dist[start] = 0;
    queue[rear++] = start;

    while (front < rear) {
        int nod = queue[front++];
        for (int i = 0; i < n; i++) {
            if (graf[nod][i] && dist[i] == INT_MAX) { 
                dist[i] = dist[nod] + 1;
                queue[rear++] = i;
            }
        }
    }

    return (dist[end] == INT_MAX) ? -1 : dist[end]; 
}

int main() {
    int a, b;
    printf("Introduceti numarul de noduri: ");
    scanf("%d", &n);

    printf("Introduceti matricea de adiacenta:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &graf[i][j]);
        }
    }

    printf("Introduceti nodurile a si b: ");
    scanf("%d %d", &a, &b);
    a--, b--; //in bfs nodurile sunt indexate de la 0 ca sa putem introduce
        // nodurile de la 1 la n si nu de la 0 la n-1
    
    int lungime = bfs(a, b);
    printf("Drumul de lungime minima intre %d si %d: %d\n", a + 1, b + 1, lungime);

    return 0;
}
