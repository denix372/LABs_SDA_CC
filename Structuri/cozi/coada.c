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

void enqueue(Nod *lista, int x)
{
    Nod *nou = malloc(sizeof(Nod));
    nou -> x = x;
    nou -> next = NULL;

    Nod *t = lista;
    while(t -> next != NULL)
        t = t -> next;
    t -> next = nou;
}

int dequeue(Nod *lista){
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
        enqueue(lista, x);

    afisare(lista);
    dequeue(lista);
    afisare(lista);

    return 0;
}

