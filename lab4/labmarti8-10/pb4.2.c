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
void elimina_duplicate(Nod *lista) {
    Nod *p = lista->next;
    while (p != NULL) {
        Nod *t = p->next;
        while (t != NULL) {
            if (t->x == p->x) {
                if (t->prev != NULL) 
                    t->prev->next = t->next;
                
                if (t->next != NULL) 
                    t->next->prev = t->prev;
                
                Nod *aux = t;
                t = t->next;
                free(aux);
            } else 
                t = t->next;
        }
        p = p->next;
    }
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
    elimina_duplicate(lista);
    afisare(lista);

    return 0;
}
