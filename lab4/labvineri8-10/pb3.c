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
    Nod *p = lista;
    while(p->next && p->next ->x < x)
        p = p-> next;

    nou -> next = p-> next;
    if (p->next != NULL ) {
        p->next->prev = nou;
    }
    p->next = nou;
}


void afisare(Nod *lista) {
    Nod *t = lista->next;
    while (t != NULL) {
        printf("%d -> ", t->x);
        t = t->next;
    }
    printf("NULL\n");
}


int main() {
    Nod *lista = creeaza();
    int x;

    while (scanf("%d", &x) > 0)
        ins(lista, x);

    afisare(lista);

    return 0;
}
