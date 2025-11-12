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

int mijloc(Nod *lista){
    Nod *p=lista->next;
    int k=0;
    while(p!=NULL)
    {
        p=p->next;
        k++;
    }
    if(k%2==0) return k/2;
    else return (k-1)/2 + 1;
}
int main(){
    int x,n,m;
    Nod *lista=creeaza();
    while(scanf("%d",&x)>0)
        ins(lista,x);
    afisare(lista);
    printf("%d\n", mijloc(lista));
    return 0;
    
}