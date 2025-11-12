#include <stdio.h>
#include <stdlib.h>

typedef struct Nod{
    int x;
    struct Nod *next;
}Nod;

Nod *creeaza(){
    Nod *dummy = malloc(sizeof(Nod));
    dummy->next = NULL;
    return dummy;
}
//1
void push(Nod *stiva, int x){
    Nod *nou = malloc(sizeof(Nod));
    nou -> x = x;
    nou -> next = stiva -> next;
    stiva -> next = nou;
}
//2
void pop(Nod *stiva){
    Nod *p = stiva ->next;
    stiva -> next = p -> next;
    free(p);
}
//3
int top(Nod *stiva){
    return stiva->next->x;
}
//4 
int is_empty(Nod *stiva){
    if(stiva->next==NULL) return 1;
    else return 0;
}

//5
void free_stack(Nod *stiva){
    while(stiva->next!=NULL)
        pop(stiva);
}

void afisare(Nod *stiva){
    Nod *p = stiva -> next;
    while(p){
        printf("|%d|\n", p->x);
        p = p->next;
    }
}

int main(){
    int x;
    Nod *stiva= creeaza();
    while(scanf("%d",&x)>0)
        push(stiva,x);
    afisare(stiva);
    printf("varful este %d\n", top(stiva));
    free_stack(stiva);
    if(is_empty(stiva))
        printf("Stiva e goala\n");
    return 0;
}