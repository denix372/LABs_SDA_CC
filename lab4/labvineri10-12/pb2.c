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


void afisare(Nod *lista) {
    Nod *t = lista->next;
    while (t != NULL) {
        printf("%d -> ", t->x);
        t = t->next;
    }
    printf("NULL\n");
}

void mutareParImpar(Nod *lista) {
    Nod *p = lista->next;
    Nod *lista2=  creeaza();

    while (p != NULL) {
        Nod *urmator = p->next; 

        if (p->x % 2 != 0) { 
            int aux = p -> x;
            if (p->prev != NULL)
                p->prev->next = p->next;
            if (p->next != NULL)
                p->next->prev = p->prev;
            if (lista->next == p)
                lista->next = p->next;
            free(p);
            insLast(lista2, aux);
        }
        p = urmator; 
    }
    while(lista2->next)
    {
        insLast(lista, lista2->next->x);
        lista2 =  lista2->next;
    }
}

int main() {
    Nod *lista = creeaza();
    int x;

    while (scanf("%d", &x) > 0) 
        ins(lista, x);
    mutareParImpar(lista);
    afisare(lista);

    return 0;
}
