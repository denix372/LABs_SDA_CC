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
    nou->prev = lista;

    if (lista->next != NULL) {
        lista->next->prev = nou;
    }
    lista->next = nou;
}

void insLast(Nod *lista, int x) {
    Nod *nou = malloc(sizeof(Nod));
    nou->x = x;

    Nod *t = lista;
    while (t->next != NULL) {
        t = t->next;
    }

    nou->next = NULL;
    nou->prev = t;
    t->next = nou;
}

Nod *cautare(Nod *lista, int x) {
    Nod *t = lista->next;
    while (t != NULL && t->x != x) {
        t = t->next;
    }
    return t;
}

void insD(Nod *lista, int x, int d) {
    Nod *p = cautare(lista, d);
    if (p == NULL) {
        printf("Nu s-a găsit elementul %d\n", d);
        return;
    }
    Nod *nou = malloc(sizeof(Nod));
    nou->x = x;
    nou->next = p->next;
    nou->prev = p;

    if (p->next != NULL) {
        p->next->prev = nou;
    }
    p->next = nou;
}

int elim(Nod *lista) {
    if (lista->next == NULL) {
        printf("Lista este goală\n");
        return -1;
    }
    Nod *p = lista->next;
    int rez = p->x;
    lista->next = p->next;

    if (p->next != NULL) {
        p->next->prev = lista;
    }
    free(p);
    return rez;
}

int elimLast(Nod *lista) {
    if (lista->next == NULL) {
        printf("Lista este goală\n");
        return -1;
    }
    Nod *t = lista;
    while (t->next != NULL) {
        t = t->next;
    }

    int rez = t->x;
    if (t->prev != NULL) {
        t->prev->next = NULL;
    }
    free(t);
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
    Nod *t = lista;
    if (t->next == NULL) {
        printf("Lista este goală\n");
        return;
    }
    
    while (t->next != NULL) 
        t = t->next;
    
    while (t->prev != NULL) {
        printf("%d <- ", t->x);
        t = t->prev;
    }
    printf("NULL\n");
}


void elimD(Nod *lista, int d) {
    Nod *p = cautare(lista, d); 
    if (p == NULL) {
        printf("Elementul %d nu a fost găsit\n", d);
        return;
    }
    if (p->prev != NULL) 
        p->prev->next = p->next;
    if (p->next != NULL) 
        p->next->prev = p->prev;
    if (lista->next == p) 
       lista->next = p->next;
    free(p);
}

int main() {
    Nod *lista = creeaza();
    int x;

    while (scanf("%d", &x) > 0) {
        ins(lista, x);
    }

    afisare(lista);
    afisareInv(lista);

    elim(lista);
    elimLast(lista);

    afisare(lista);

    return 0;
}
