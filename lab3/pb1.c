#include <stdio.h>
#include <stdlib.h>

typedef struct Varf{
    int x,y;
    struct Varf *next;
}Varf;

Varf *creeaza( Varf *dummy){
    dummy = malloc(sizeof(Varf));
    dummy -> next = dummy;
    return dummy;
}

void ins(Varf *lista, int x, int y){
    Varf *nou = malloc(sizeof(Varf));
    nou -> x = x;
    nou -> y = y;
    nou -> next = lista -> next;
    lista->next = nou;
}

int del(Varf *lista){
    Varf *p = lista -> next;
    lista->next =  p->next ;
    free(p);
    return 1;
}

void afisare(Varf *lista){
    Varf *p= lista -> next;
    do
    {
        printf("(%d,%d) -> ", p->x, p->y);
        p= p->next;
    }while(p!=lista);
    printf("(inceput)\n");
}

int main(){
    int x, y;
    Varf *poligon = creeaza(poligon);
    while(scanf("%d%d",&x,&y)>0)
        ins(poligon,x,y);
    afisare(poligon);
    while(poligon->next!= poligon)
        del(poligon);
    free(poligon); 
    return 0;
}