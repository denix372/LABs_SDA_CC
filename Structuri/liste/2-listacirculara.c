#include <stdio.h>
#include <stdlib.h>

typedef struct Nod{
    int x;
    struct Nod *next;
}Nod;

Nod *creeaza(Nod *lista){
    lista = malloc(sizeof(Nod));
    lista->next = lista; 
    return lista;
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

    Nod *t = lista;
    while(t->next != lista)
        t = t->next;
    nou->next = lista;
    t->next = nou;
}

Nod *cautare(Nod *lista, int x) {
    Nod *t = lista->next;
    while(t->next != lista && t->x != x)
        t = t->next;
    if(t == lista) return NULL;
    return t;
}

void insD(Nod *lista, int x, int d) {
    Nod *nou = malloc(sizeof(Nod));
    nou->x = x;
    Nod *p = cautare(lista, d);
    if(p == NULL) {
        printf("Nu s-a gasit elementul %d", d);
        return;
    }
    nou->next = p->next;
    p->next = nou;
}

int elim(Nod *lista) {
    if(lista->next == lista) {
        printf("Lista e goala\n");
        return -1;
    }
    Nod *p = lista->next;
    int rez = p->x;
    lista->next = p->next;
    free(p);
    return rez;
}

int elimLast(Nod *lista) {
    Nod *p = lista;
    Nod *prev = NULL;
    while(p->next != lista) {
        prev = p;
        p = p->next;
    }
    int rez = p->x;
    if(prev == NULL) lista->next = lista;
    else prev->next = lista;
    free(p);
    return rez;
}

void afisare(Nod *lista) {
    Nod *t = lista->next;
    do {
        printf("%d -> ", t->x);
        t = t->next;
    } while(t != lista);
    printf("(inceput) <^>\n");
}

void afisareInv(Nod *lista, Nod *current) {
    if(current == lista) return;
    afisareInv(lista, current->next);
    printf("%d <- ", current->x);
}

int main() {
    int x;
    Nod *lista = creeaza(lista);

    while(scanf("%d", &x) > 0)
        ins(lista, x);
    afisare(lista);

    insD(lista, 11, 3);
    insLast(lista, 10);
    afisare(lista);

    elim(lista);
    elimLast(lista);
    afisareInv(lista, lista->next);
    printf("(inceput) <^>\n");

    return 0;
}
