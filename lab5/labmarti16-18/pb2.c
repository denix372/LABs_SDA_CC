#include <stdio.h>
#include <stdlib.h>

typedef struct Nod {
    int x;
    struct Nod *next;
} Nod;

Nod *creeaza() {
    Nod *dummy = malloc(sizeof(Nod));
    dummy->next = NULL;
    return dummy;
}

void enqueue(Nod *lista, int x) {
    Nod *nou = malloc(sizeof(Nod));
    nou->x = x;
    nou->next = NULL;

    Nod *t = lista;
    while (t->next != NULL)
        t = t->next;
    t->next = nou;
}

int dequeue(Nod *lista) {
    if (lista->next == NULL) {
        printf("Lista e goala\n");
        return -1;
    }

    Nod *p = lista->next;
    int rez = p->x;
    lista->next = p->next;
    free(p);
    return rez;
}

void afisareVector(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void radixSort(int arr[], int n) {
    Nod *queues[10];
    for (int i = 0; i < 10; i++)
        queues[i] = creeaza(); 

    int max = arr[0];
    for (int i = 1; i < n; i++)
        if (arr[i] > max) max = arr[i];

    int exp = 1; 
    while (max / exp > 0) {
        for (int i = 0; i < n; i++) {
            int digit = (arr[i] / exp) % 10; 
            enqueue(queues[digit], arr[i]);
        }

        int index = 0;
        for (int i = 0; i < 10; i++) 
            while (queues[i]->next != NULL) 
                arr[index++] = dequeue(queues[i]);

        exp *= 10; 
    }

    for (int i = 0; i < 10; i++) 
        free(queues[i]);
}

int main() {
    int n;
    printf("Introduceți numărul de elemente: ");
    scanf("%d", &n);

    int arr[n];
    printf("Introduceți elementele:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Vector înainte de sortare:\n");
    afisareVector(arr, n);

    radixSort(arr, n);

    printf("Vector după sortare:\n");
    afisareVector(arr, n);

    return 0;
}
