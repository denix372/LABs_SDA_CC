#include <stdio.h>
#include <stdlib.h>

typedef struct Nod {
    int x;
    struct Nod *next;
    struct Nod *prev;
} Nod;

Nod *creeaza() {
    Nod *dummy = malloc(sizeof(Nod));
    dummy->next = NULL;
    dummy->prev = NULL;
    return dummy;
}

void ins(Nod *lista, int x) {
    Nod *nou = malloc(sizeof(Nod));
    nou->x = x;
    nou->next = lista->next;
    nou->prev = NULL;

    if (lista->next != NULL) {
        lista->next->prev = nou;
    }
    lista->next = nou;
}

void afisare(Nod *lista) {
    Nod *t = lista->next;
    while (t != NULL) {
        printf("%d -> ", t->x);
        t = t->next;
    }
    printf("NULL\n");
}


void inversare(Nod *lista) {
    Nod *p = lista->next;
    Nod *aux = NULL;

    while (p != NULL) {
        Nod *aux = p->next;
        p->next = p->prev;
        p ->prev = aux;
        aux = p;
        p = aux;
    }

    if (aux != NULL) 
        lista->next = aux;
}

int main() {
    Nod *lista = creeaza();
    int x;

    while (scanf("%d", &x) > 0) 
        ins(lista, x);
    inversare(lista);
    afisare(lista);
    return 0;
}
