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
    while(p->next!=NULL && p->next-> x < x)
        p=p->next;
    nou -> next = p-> next;
    p-> next = nou; 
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

Nod *interclasare(Nod *lista1, Nod *lista2){
    Nod *lista3= creeaza();
    Nod *p= lista1->next;
    Nod *t= lista2->next;
    while(p!=NULL && t!=NULL){
        if(p->x < t -> x) {
            ins(lista3, p->x);
            p=p->next;
        }
        else{
            ins(lista3 , t->x);
            t= t->next;
        }
    }
    while(p!=NULL){
        ins(lista3,p->x);
        p=p->next;
    }

    while(t!=NULL) {
        ins(lista3, t->x);
        t= t->next;
    }
    return lista3;
}

int main(){
    int x,n,m;
    Nod *lista1=creeaza();
    Nod *lista2= creeaza();
    scanf("%d",&n);
    for(int i=0;i<n;i++){
        scanf("%d",&x);
        ins(lista1,x);
    }
    scanf("%d",&n);
    for(int i=0;i<n;i++){
        scanf("%d",&x);
        ins(lista2,x);
    }


    Nod *lista3= interclasare(lista1,lista2);
    afisare(lista3);
    return 0;
    
}