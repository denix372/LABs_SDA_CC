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

int delLast(Nod *lista) {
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

void elimDth(Nod *lista, int n) {
    Nod *fast = lista;
    Nod *slow = lista;

    for (int i = 1; i < n; i++) 
        fast = fast->next;

    Nod *prev = NULL;
    while (fast->next != NULL) {
        prev = slow;
        slow = slow->next;
        fast = fast->next;
    }

    if (prev == NULL)
        lista->next = slow->next;
    else 
        prev->next = slow->next;

    free(slow);
}


int main() {
    Nod *lista = creeaza();
    int x;
    while (scanf("%d", &x) > 0) 
        ins(lista, x);
    elimDth(lista,3);
    afisare(lista);

    return 0;
}
