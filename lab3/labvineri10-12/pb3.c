#include <stdio.h>
#include <stdlib.h>

typedef struct Nod{
    int x;
    struct Nod *next, *prev;
}Nod;

Nod *creeaza(){
    Nod *dummy= malloc(sizeof(Nod));
    dummy->next = NULL;
    dummy->prev= NULL;
    return dummy;
}

void ins(Nod *lista, int x){
    Nod *nou = malloc(sizeof(Nod));
    nou -> x = x;
    nou -> next = lista -> next;
    if(lista -> next != NULL)
        lista -> next -> prev = nou;
    lista -> next = nou;
}

void insLast(Nod *lista, int x){
    Nod *nou = malloc(sizeof(Nod));
    nou -> x = x;
    Nod *p = lista;
    while(p->next!=NULL)
        p=p->next;
    nou -> next = NULL;
    nou -> prev = p;
    p->next = nou;
}

void elim(Nod *lista){
    Nod *p= lista->next;
    if(p!=NULL)
        p->next->prev= lista;
    lista -> next = p->next;
    free(p);
}

void elimLast(Nod *lista){
    Nod *p = lista;
    while(p->next!=NULL)
        p=p->next;
    if(p->prev!= NULL)
        p -> prev -> next = NULL;
    free(p);
}


void afisare(Nod *lista){
    Nod *p=lista->next;
    while(p!=NULL){
        printf("%d -> ", p->x);
        p= p-> next;
    }
    printf("NULL\n");
}

void elimNeg(Nod *lista){
    Nod *p= lista->next;
    while(p!=NULL){
        if(p->x<0){
            Nod *de_sters = p; 
            p = p->next;       
            if(de_sters->prev != NULL)
                de_sters->prev->next = de_sters->next;
            if(de_sters->next != NULL)
                de_sters->next->prev = de_sters->prev;
            free(de_sters);
        }
        else p=p->next;
    }
}

int minim(Nod *lista){
    Nod *p = lista -> next;
    int x= 99999999;
    while(p!=NULL){
        if( x> p->x) x= p->x;
        p=p->next;
    }
    return x;
}

int main(){
    int x;
    Nod *lista=creeaza();
    while(scanf("%d",&x)>0)
        ins(lista,x);
    elimNeg(lista);
    afisare(lista);
    printf("%d\n", minim(lista));
    
}