#include <stdio.h>
#include <stdlib.h>

typedef struct Nod{
    int x;
    struct Nod* next;
}Nod;

Nod* creeaza()
{
    Nod *dummy=malloc(sizeof(Nod));
    dummy-> next = NULL;
    return dummy;
}

void push(Nod *lista, int x)
{
    Nod *nou = malloc(sizeof(Nod));
    nou -> x = x;
    nou -> next = lista -> next;
    lista -> next = nou;
}

int pop(Nod *lista){
    Nod *t = lista -> next;
    int rez = t -> x;
    lista -> next = t-> next;
    free(t);
    return rez;
}

void afisare(Nod *lista){
    Nod *p= lista -> next;
    while( p!=NULL)
    {
        printf("%d -> ", p->x);
        p= p-> next;
    }
    printf("NULL\n");
}

Nod *inversare(Nod *lista)
{
    Nod* prev = NULL;
    Nod* p = lista -> next ;
    Nod *next = NULL;
    while(p != NULL)
    {
        next = p->next; //aux;
        p->next = prev;
        prev = p;
        p = next;
    }
    lista-> next = prev;
    return lista;
}

int main()
{
    Nod *lista=creeaza();
    int x;
    while(scanf("%d",&x)>0)
        push(lista, x);
    afisare(lista);
    afisare( inversare(lista));
    return 0;
}