#include <stdio.h>
#include <stdlib.h>

typedef struct Nod{
    int x;
    struct Nod *next;
    struct Nod *prev;
}Nod;

Nod *creeaza(){
    Nod* dummy = malloc(sizeof(Nod));
    dummy-> next = NULL;
    dummy-> prev = NULL;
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
    if(lista->next == NULL)
    {
        printf("lista este goala\n");
        return -1;
    }
    Nod *p= lista -> next;
    lista -> next = p->next;
    if(p->next !=NULL)
        p->next->prev= lista;
    free(p);
    return 1;
}

void afisare(Nod *lista){
    Nod *p = lista->next;
    while(p!=NULL)
    {
        printf("%d -> ",p->x);
        p = p->next;
    }
    printf("NULL\n");
}

void inserare(Nod* lista1, Nod* lista2)
{
    Nod *p= lista1->next;
    while( p !=NULL) {
        Nod *t = lista2->next;
        while(t!=NULL) {
            if( t->x == p->x) 
                printf("%d -> ", p->x);
            t = t->next;
        }
        p= p ->next;
    }
    printf("NULL\n");
}

int main()
{
    Nod *lista1=creeaza();
    Nod *lista2=creeaza();
    int x,n;
    scanf("%d",&n);
    for(int i=0;i<n;i++)
    {
        scanf("%d",&x);
        ins(lista1,x);
    }
    scanf("%d",&n);
    for(int i=0;i<n;i++)
    {
        scanf("%d",&x);
        ins(lista2,x);
    }

    afisare(lista1);
    afisare(lista2);
    
    inserare(lista1,lista2);

    
    while(lista1->next!=NULL)
        del(lista1);
    while(lista2->next!=NULL)
        del(lista2);
    free(lista1);
    free(lista2);
    return 0;
}