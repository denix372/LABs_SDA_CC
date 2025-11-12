#include <stdio.h>
#include <stdlib.h>

typedef struct Nod{
    int x;
    struct Nod *next;
}Nod;

Nod *creeaza(){
    Nod *dummy = malloc(sizeof(Nod));
    dummy -> next = NULL;
    return dummy;
}

void push(Nod *lista, int x)
{
    Nod *nou = malloc( sizeof(Nod));
    nou -> x= x;
    nou -> next = lista -> next;
    lista -> next = nou;
}

int pop(Nod *lista)
{
    if(lista -> next == NULL){
        printf("lista e goala");
        return -1;
    }

    Nod *p= lista -> next;
    int rez= p-> x;
    lista -> next = p-> next;
    free(p);
    return rez;
}

void afisare(Nod *lista){
    Nod *t = lista->next;
    while(t!=NULL){
        printf("%d ", t -> x);
        t = t->next;
    }
    printf("\n");
}


int main()
{
    Nod *lista = creeaza();
    int x;
    while(scanf("%d", &x) > 0)
        push(lista, x);

    afisare(lista);
    pop(lista);
    afisare(lista);

    return 0;
}

