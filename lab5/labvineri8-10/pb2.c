#include <stdio.h>
#include <stdlib.h>


typedef struct Nod {
    int x, y, suma;
    struct Nod *next;
} Nod;

Nod *creeazaCoada() {
    return NULL;
}

void enqueue(Nod **coada, int x, int y, int suma) {
    Nod *nou = malloc(sizeof(Nod));
    nou->x = x;
    nou->y = y;
    nou->suma = suma;
    nou->next = NULL;

    if (*coada == NULL) {
        *coada = nou;
    } else {
        Nod *t = *coada;
        while (t->next != NULL)
            t = t->next;
        t->next = nou;
    }
}

Nod *dequeue(Nod **coada) {
    if (*coada == NULL) {
        return NULL;
    }

    Nod *t = *coada;
    *coada = (*coada)->next;
    return t;
}


int esteValid(int x, int y, int n) {
    return x >= 0 && y >= 0 && x < n && y < n;
}


int sumaMaximaCuCoada(int matrice[100][100], int n) {
    int dx[] = {0, 1};
    int dy[] = {1, 0};

    Nod *coada = creeazaCoada();
    enqueue(&coada, 0, 0, matrice[0][0]);
    int sumaMaxima = 0;

    while (coada != NULL) {
        Nod *curent = dequeue(&coada);
        int x = curent->x;
        int y = curent->y;
        int suma = curent->suma;

        if (x == n - 1 && y == n - 1) 
            if (suma > sumaMaxima) 
                sumaMaxima = suma;
        for (int i = 0; i < 2; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (esteValid(nx, ny, n)) 
                enqueue(&coada, nx, ny, suma + matrice[nx][ny]);
        }
        free(curent); 
    }
    return sumaMaxima;
}

int main() {
    int n;
    int matrice[100][100];
    scanf("%d", &n);
    for (int i = 0; i < n; i++) 
        for (int j = 0; j < n; j++) 
            scanf("%d", &matrice[i][j]);

    int rezultat = sumaMaximaCuCoada(matrice, n);
    printf("Suma maxima a unei cai este: %d\n", rezultat);
    return 0;
}
