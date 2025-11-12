#include <stdio.h>
#include <stdlib.h>

typedef struct Nod{
    int x;
    struct Nod *next;
    struct Nod *prev;
}Nod;

Nod* creeaza()
{
    Nod *dummy = malloc(sizeof(Nod));
    dummy -> next = NULL;
    dummy -> prev = NULL;
    return dummy;
}


void ins(Nod *lista, int x){
    Nod *nou = malloc(sizeof(Nod));
    nou -> x = x;
    nou -> next = lista -> next;
    nou -> prev = lista;
    if (lista->next != NULL) {
        lista->next->prev = nou;
    }
    lista -> next = nou;
}

int del(Nod *lista){
    if(lista -> next == lista){
        printf("Lista e goala\n");
        return -1;
    }
    Nod *p = lista -> next;
    lista -> next = p -> next;
    if (p->next != NULL) {
        p->next->prev = lista;
    }
    free(p);
    return 1;
}

void afisare(Nod *lista){
    Nod *p = lista-> next;
    while( p != NULL){
        printf("%d -> ", p->x);
        p = p-> next;
    }
    printf("NULL\n");
}

int palindrom(Nod *lista){
    if (lista->next == NULL) 
        return 1; 
    Nod *p = lista-> next;
    Nod *t = lista -> next;
    while (t->next != NULL) {
        t = t->next; 
    }

    while (p != NULL && t != NULL ) {
        if (t->x != p->x) return 0;
        t = t->prev;
        p = p->next;
    }
    return 1;
}

int main()
{
    Nod *lista= creeaza();
    int x;
    while( scanf("%d",&x) > 0)
        ins(lista, x);
    afisare(lista);

    if(palindrom(lista) == 1) 
        printf("Lista este palindrom\n");
    else printf("NU este palidrom\n");

    while(lista-> next !=NULL)
        del(lista);
    free(lista);
    return 0;
}
