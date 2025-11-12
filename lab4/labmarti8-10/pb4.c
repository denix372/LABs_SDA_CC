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
    while (t->next != NULL) {
        t = t->next;
    }
    while (t->prev != NULL) {
        printf("%d <- ", t->x);
        t = t->prev;
    }
    printf("NULL\n");
}


void swap(int *a, int *b){
    int aux = *a;
    *a = *b;
    *b = aux;
}

void sortare(Nod *lista) {
    for(Nod *p = lista->next; p != NULL; p = p->next) 
        for(Nod *t = p->next; t != NULL; t = t->next)  
            if(p->x > t->x) 
                swap(&(p->x), &(t->x));
}



int main() {
    Nod *lista = creeaza();
    int x;
    while (scanf("%d", &x) > 0) 
        ins(lista, x);
    sortare(lista);
    afisare(lista);

    return 0;
}
