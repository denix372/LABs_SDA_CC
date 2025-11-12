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

void afisare(Nod *lista) {
    Nod *t = lista->next;
    while (t != NULL) {
        printf("%d -> ", t->x);
        t = t->next;
    }
    printf("NULL\n");
}

int verifEq(Nod *lista1, Nod *lista2){
    Nod *p = lista1->next;
    Nod *t=  lista2->next;
    while(p && t){
        if(p->x!=t->x) return 0;
        p = p->next;
        t = t->next;
    }
    return 1;
}

int main() {
    Nod *lista1 = creeaza();
    Nod *lista2 = creeaza();
    int x,n;

    scanf("%d",&n);
    for(int i=0;i<n;i++){
        scanf("%d",&x);
        ins(lista1,x);
    }

    scanf("%d",&n);
    for(int i=0;i<n;i++){
        scanf("%d",&x);
        ins(lista2,x);
    }
    printf("%d\n", verifEq(lista1,lista2));

    return 0;
}
