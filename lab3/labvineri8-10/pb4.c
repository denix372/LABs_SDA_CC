#include <stdio.h>
#include <stdlib.h>

typedef struct Nod {
    int x;
    struct Nod *next, *prev;
}Nod;

Nod *creeaza(){
    Nod *lista= malloc(sizeof(Nod));
    lista -> next = NULL;
    lista -> prev = NULL;
    return lista; //dummy;
}

void ins(Nod *lista, int x){
    Nod *nou = malloc(sizeof(lista));
    nou -> x = x;
    nou -> next = lista -> next;
    if(lista -> next != NULL)
        lista -> next -> prev = nou;
    lista -> next = nou;
}

void elim(Nod *lista){
    Nod *p = lista -> next;
    lista -> next = p -> next;
    if(p->next != NULL) 
        p->next -> prev = lista;
    free(p);
}

void insLast(Nod *lista, int x){
    Nod *nou = malloc(sizeof(lista));
    nou -> x = x;
    Nod *p = lista;
    while(p->next!= NULL)
        p= p-> next;
    nou -> next = NULL;
    nou -> prev = p;
    p -> next = nou;
}

void elimLast(Nod *lista){
    Nod *t = lista;
    while(t->next!=NULL)
        t = t -> next;
    if( t-> prev !=NULL)
        t -> prev -> next = NULL;
    free(t);
}

void afisare(Nod *lista){
    Nod *p =lista -> next;
    while(p!=NULL){
        printf("%d -> ", p->x);
        p = p -> next;
    }
    printf("NULL\n");
}

Nod *gasireN(Nod *lista, int n){
    Nod *p= lista -> next;
    int k=1;
    while(p!=NULL && k!=n){
        k++;
        p=p->next;
    }
    printf("Elementul al %d-lea de la FINALUL LISTEI este %d",n, p->x );
    return p;
}

int main(){
    int x;
    Nod *lista= creeaza();
    while(scanf("%d",&x)>0)
        ins(lista, x);
    gasireN(lista, 4);
}