#include <stdio.h>
#include <stdlib.h>

typedef struct Nod{
    int x;
    struct Nod *next;
    struct Nod *prev;
}Nod;

Nod *creeaza(){
    Nod* dummy = malloc(sizeof(Nod));
    dummy -> next = NULL;
    return dummy;
}


void ins(Nod *lista,int x){
    Nod *nou = malloc(sizeof(Nod));
    nou -> x = x;
    nou -> next = lista->next;
    nou -> prev = lista; 
    if(lista->next !=NULL)
        lista -> next ->prev = nou;
    lista->next = nou;
}


int del(Nod *lista){
    if(lista -> next == NULL)
    {
        printf("Lista este goala\n");
        return -1;
    }

    Nod *p = lista -> next;
    lista->next = p-> next;
    if(p->next != NULL)
        p->next->prev = lista;
    free(p);
    return 1;
}

void afisare(Nod *lista){
    Nod *t= lista->next;
    while(t != NULL){
        printf("%d -> ", t->x);
        t = t->next;
    }
    printf("NULL\n");
}

void sortare(Nod *lista){

    Nod *t = lista->next->next;
    while(t !=NULL){
        Nod *prev= t->prev;
        Nod *aux = t;
        t = t -> next;

        prev->next = aux->next;
        if(aux->next != NULL)
            aux->next->prev = prev;

        Nod *p = lista;
        while(p->next != NULL && p->next->x < aux->x)
            p = p -> next;

        aux->next = p->next;
        aux -> prev = p;
        if(p->next != NULL)
            p -> next -> prev = aux;
        p -> next = aux;
    }
}

/*

void sortare(Nod *lista) {
    int sorted = 0;
    while (!sorted) {
        sorted = 1;
        Nod *p = lista->next; // Pornim de la primul nod util

        while (p != NULL && p->next != NULL) {
            if (p->x > p->next->x) { // Comparăm valorile nodurilor
                int temp = p->x;       // Schimbăm valorile între noduri
                p->x = p->next->x;
                p->next->x = temp;
                sorted = 0;           // Indicam că am făcut o modificare
            }
            p = p->next; // Trecem la nodul următor
        }
    }
} */

int main()
{
    Nod *lista = creeaza();
    int x;
    while(scanf("%d",&x) >0)
        ins(lista,x);

    sortare(lista);
    afisare(lista);

    while(lista->next !=NULL)
        del(lista);
    free(lista);
    return 0;
}

