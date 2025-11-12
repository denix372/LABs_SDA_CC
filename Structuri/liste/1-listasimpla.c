#include <stdio.h>
#include <stdlib.h>

typedef struct Nod {
    int x;
    struct Nod *next;
} Nod;

Nod *creeaza() {
    return NULL;
}

void ins(Nod **lista, int x) {
    Nod *nou = malloc(sizeof(Nod));
    nou->x = x;
    nou->next = *lista;
    *lista = nou;
}

void insLast(Nod **lista, int x) {
    Nod *nou = malloc(sizeof(Nod));
    nou->x = x;
    nou->next = NULL;

    if (*lista == NULL) {
        *lista = nou;
        return;
    }

    Nod *t = *lista;
    while (t->next != NULL) {
        t = t->next;
    }
    t->next = nou;
}

Nod *cautare(Nod *lista, int x) {
    Nod *t = lista;
    while (t != NULL && t->x != x) {
        t = t->next;
    }
    return t;
}

void insD(Nod *lista, int x, int d) {
    Nod *nou = malloc(sizeof(Nod));
    nou->x = x;

    Nod *p = cautare(lista, d);
    if (p == NULL) {
        printf("Nu s-a găsit elementul %d\n", d);
        free(nou);
        return;
    }

    nou->next = p->next;
    p->next = nou;
}

int elim(Nod **lista) { 
    if (*lista == NULL) {
        printf("Lista este goală\n");
        return -1;
    }

    Nod *p = *lista;
    int rez = p->x;
    *lista = p->next;
    free(p);
    return rez;
}

int elimLast(Nod **lista) { 
    if (*lista == NULL) {
        printf("Lista este goală\n");
        return -1;
    }

    if ((*lista)->next == NULL) {
        int rez = (*lista)->x;
        free(*lista);
        *lista = NULL;
        return rez;
    }

    Nod *t = *lista, *prev = NULL;
    while (t->next != NULL) {
        prev = t;
        t = t->next;
    }

    int rez = t->x;
    prev->next = NULL;
    free(t);
    return rez;
}

void afisare(Nod *lista) {
    Nod *t = lista;
    while (t != NULL) {
        printf("%d -> ", t->x);
        t = t->next;
    }
    printf("NULL\n");
}

void afisareInv(Nod *lista) {
    if (lista == NULL) return;
    if (lista->next != NULL) afisareInv(lista->next);
    else printf("NULL");
    if (lista->x != 0)  printf(" <- %d", lista->x);
}

int main() {
    Nod *lista = creeaza();
    int x;

    printf("Introduceți numere pentru listă (CTRL+D pentru a opri):\n");
    while (scanf("%d", &x) > 0) {
        ins(&lista, x);
    }

    afisare(lista);
    afisareInv(lista);
    printf("\n");

    elim(&lista);       
    elimLast(&lista);   
    afisare(lista);
    return 0;
}
