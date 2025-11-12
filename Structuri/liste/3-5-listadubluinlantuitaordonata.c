#include <stdio.h>
#include <stdlib.h>

typedef struct Nod{
    int x;
    struct Nod *next;
    struct Nod *prev;
}Nod;

//vom implementa o lista dublu inlantuita ordonata
Nod *creeaza(){
    Nod* dummy = malloc(sizeof(Nod));
    dummy -> next = NULL;
    return dummy;
}


void ins(Nod* lista, int x){
    Nod *nou = malloc( sizeof(Nod));
    nou -> x = x;

    Nod *p = lista;
    while( p-> next != NULL && p->next->x < x)
        p = p-> next;
    
    nou -> next = p-> next;
    nou -> prev = p;
    if(p -> next != NULL)
        p->next->prev = nou;
    p -> next = nou;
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

int main()
{
    Nod *lista = creeaza();
    int x;
    while(scanf("%d",&x) >0)
        ins(lista,x);

    afisare(lista);

    while(lista->next !=NULL)
        del(lista);
    free(lista);
    return 0;
}

