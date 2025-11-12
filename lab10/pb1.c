#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 100

int vizitat[MAX_NODES];
int graf[MAX_NODES][MAX_NODES];
int n; // numărul de noduri

void dfs(int nod) {
    vizitat[nod] = 1;
    for (int i = 0; i < n; i++) {
        if (graf[nod][i] && !vizitat[i]) {
            dfs(i);
        }
    }
}

int numarComponenteConexe() {
    int numarComponente = 0;
    for (int i = 0; i < n; i++) {
        if (!vizitat[i]) {
            dfs(i);
            numarComponente++;
        }
    }
    return numarComponente;
}

int main() {
    printf("Introduceti numarul de noduri: ");
    scanf("%d", &n);

    printf("Introduceti matricea de adiacenta:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &graf[i][j]);
        }
    }

    printf("Numarul de componente conexe: %d\n", numarComponenteConexe());

    return 0;
}
