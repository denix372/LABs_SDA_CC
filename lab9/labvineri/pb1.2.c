#include <stdio.h>
#include <stdlib.h>

typedef struct graf {
    int n, m;
    int **a;
} graf;

graf initGraf(graf g, int n) {
    g.n = n;
    g.m = 0;
    g.a = malloc((n + 1) * sizeof(int *));
    for (int i = 0; i <= g.n; i++)
        g.a[i] = calloc(n + 1, sizeof(int));
    return g;
}

graf insertGraf(graf g, int x, int y) {
    g.a[x][y] = 1;
    g.a[y][x] = 1;
    g.m++;
    return g;
}

int getEdge(graf g, int x, int y) { return g.a[x][y]; }

int numarPrieteniComuni(graf g, int u, int v) {
    int count = 0;
    for (int j = 1; j <= g.n; j++) {
        if (getEdge(g, u, j) && getEdge(g, v, j))
            count++;
    }
    return count;
}

/*
 * Funcția bfs() parcurge graful în lățime, calculând distanța minimă
 * de la nodul "start" către fiecare alt nod.
 * După aceasta, pentru fiecare nod (diferit de "start"),
 * se calculează numărul de prieteni comuni cu "start" și se afișează
 * dacă fie distanța (gradul de prietenie) este <= N, fie numărul
 * de prieteni comuni este <= N.
 */

void bfs(graf g, int start, int N) {
    int *queue = malloc((g.n * g.n) * sizeof(int));
    int *distance = malloc((g.n + 1) * sizeof(int));
    int front = 0, rear = 0;

    // Inițializăm toate distanțele cu o valoare mare ("infinit").
    for (int i = 1; i <= g.n; i++) distance[i] = g.n + 1;
    distance[start] = 0;
    queue[rear++] = start;

    // Parcurgerea în lățime (BFS).
    while (front < rear) {
        int node = queue[front++];
        for (int i = 1; i <= g.n; i++) {
            if (getEdge(g, node, i) && distance[node] + 1 < distance[i]) {
                distance[i] = distance[node] + 1;
                queue[rear++] = i;
            }
        }
    }

    printf(
        "Utilizatorii cu grad de prietenie ≤ %d si cu cel mult %d prieteni "
        "comuni față de %d:\n",
        N, N, start);
    
    for (int i = 1; i <= g.n; i++) {
        if (i == start) continue;
        int common = numarPrieteniComuni(g, start, i);
        if (distance[i] <= N && common <= N)
            printf("Utilizator %d (grad %d, %d prieteni comuni)\n", i,
                   distance[i], common);
    }

    free(queue);
    free(distance);
}

int main() {
    int n, x, y, start, N, M;

    /* Exemplu de input:
       Numărul de utilizatori: 5
       Scrie N (gradul maxim) și utilizatorul de start:
       2 1
       Numărul de muchii: 6
       Introdu muchiile (perechi de numere):
       1 2
       1 3
       2 3
       3 4
       3 5
       4 5
    */

    printf("Numarul de utilizatori: ");
    scanf("%d", &n);
    graf g = initGraf(g, n);

    printf("Scrie N (gradul maxim) si utilizatorul de start:\n");
    scanf("%d %d", &N, &start);

    printf("Numarul de muchii: ");
    scanf("%d", &M);
    printf("Introdu muchiile (perechi de numere):\n");
    for (int i = 0; i < M; i++) {
        scanf("%d %d", &x, &y);
        g = insertGraf(g, x, y);
    }

    bfs(g, start, N);

    for (int i = 1; i <= g.n; i++) free(g.a[i]);
    free(g.a);

    return 0;
}
