#include <stdio.h>
#include <stdlib.h>

typedef struct Nod {
    int x;
    struct Nod *next;
}Nod;

Nod *creeaza(){
    Nod *dummy = malloc(sizeof(Nod));
    dummy->next = NULL;
    return dummy;
}

//1
void enqueue(Nod *coada,int x){
    Nod *nou = malloc(sizeof(Nod));
    nou -> x = x;
    Nod *q= coada;
    while(q->next)
        q = q -> next;
    nou -> next = q -> next;
    q -> next = nou;
}
//2
void dequeue(Nod *coada){
    Nod *q= coada -> next;
    coada -> next = q -> next;
    free(q);
}
//3
int first(Nod *coada){
    return coada->next->x;
}
//4
int is_empty(Nod *coada){
    return coada -> next == NULL;
}
//5
void free_queue(Nod *coada){
    while(coada->next)
        dequeue(coada);
}

void afisare(Nod *coada){
    Nod *q=coada->next;
    while(q){
        printf("%d ",q->x);
        q = q -> next;
    }
    printf("\n");
}

int main(){
    Nod *coada=creeaza();
    int x;
    while(scanf("%d",&x)>0)
        enqueue(coada,x);
    afisare(coada);
    printf("primul element %d\n",first(coada));
    free_queue(coada);
    if(is_empty(coada))
        printf("Coada e goala\n");
    return 0;
}
