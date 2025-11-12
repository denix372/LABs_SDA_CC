#include <stdio.h>
#include <stdlib.h>

typedef struct Nod{
    int x;
    struct Nod *next;
}Nod;

Nod *creeaza(){
    Nod *lista = malloc(sizeof(Nod));
    lista->next= NULL;
    return lista;
}

void ins(Nod *lista, int x){
    Nod *nou = malloc(sizeof(Nod));
    nou -> x= x;
    Nod *p = lista;
    nou -> next = lista-> next;
    lista-> next = nou; 
}

int del(Nod *lista){
    if(lista-> next == NULL){
        printf("Lista goala\n");
        return -1;
    }
    Nod *p = lista->next;
    lista -> next = p->next;
    free(p);
    return 1;
}

void afisare(Nod *lista){
    Nod *t=lista->next;
    while(t!=NULL){
        printf("%d -> ", t->x);
        t=t->next;
    }
    printf("NULL\n");
}

Nod *inversare(Nod *lista){
    Nod *prev =NULL;
    Nod *p = lista -> next;
    Nod *next = NULL;
    while(p!=NULL){
        next = p->next;//aux
        p->next = prev;
        afisare(prev);
        prev = p;
        p = next;
    }
    lista -> next = prev;
    return lista;
}

int main(){
    int x,n,m;
    Nod *lista=creeaza();
    while(scanf("%d",&x)>0)
        ins(lista,x);

    inversare(lista);
    afisare(lista);
    return 0;
    
}