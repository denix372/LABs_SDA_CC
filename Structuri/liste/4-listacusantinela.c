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

void ins(Nod *lista, int x) {
    Nod *nou = malloc(sizeof(Nod));
    nou->x = x;
    nou->next = lista->next;
    lista->next = nou;
}

void insLast(Nod *lista, int x) {
    Nod *nou = malloc(sizeof(Nod));
    nou->x = x;
    nou->next = NULL;

    Nod *t = lista;
    while (t->next != NULL) 
        t = t->next;
    t->next = nou;
}

Nod *cautare(Nod *lista, int x) {
    Nod *t = lista->next;
    while (t != NULL && t->x != x) 
        t = t->next;
    return t;
}

void insD(Nod *lista, int x, int d) {
    Nod *nou = malloc(sizeof(Nod));
    nou->x = x;
    Nod *p = cautare(lista, d);
    if (p == NULL) {
        printf("nu s-a gasit elementul");
        free(nou);
        return;
    }

    nou->next = p->next;
    p->next = nou;
}

int elim(Nod *lista) {
    if (lista->next == NULL) {
        printf("lista e goala");
        return -1;
    }

    Nod *p = lista->next;
    int rez = p->x;
    lista->next = p->next;
    free(p);
    return rez;
}

int elimLast(Nod *lista) {
    if (lista->next == NULL) {
        printf("Lista este goala");
        return -1;
    }

    Nod *p = lista;
    Nod *prev = NULL;
    while (p->next != NULL) {
        prev = p;
        p = p->next;
    }

    int rez = p->x;
    if (prev == lista)
        lista->next = NULL;
    else
        prev->next = NULL;
    free(p);
    return rez;
}

void afisare(Nod *lista) {
    Nod *t = lista->next;
    while (t != NULL) {
        printf("%d -> ", t->x);
        t = t->next;
    }
    printf("NULL\n");
}

void afisareInv(Nod *lista) {
    if (lista == NULL) return;
    if (lista->next != NULL)
        afisareInv(lista->next);
    else
        printf("NULL");
    if (lista->x != 0)
        printf(" <- %d", lista->x);
    else
        printf("\n");
}

int main() {
    Nod *lista = creeaza();
    int x;
    while (scanf("%d", &x) > 0) 
        ins(lista, x);

    afisare(lista);
    elim(lista);
    elimLast(lista);
    afisare(lista);
    afisareInv(lista);

    return 0;
}
