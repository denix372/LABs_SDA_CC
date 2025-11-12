#include <stdio.h>
#include <stdlib.h>

typedef struct Nod{
    char x;
    struct Nod *next;
}Nod;

Nod *creeaza(){
    Nod *dummy = malloc(sizeof(Nod));
    dummy->next = NULL;
    return dummy;
}

void push(Nod *stiva, char x){
    Nod *nou = malloc(sizeof(Nod));
    nou -> x = x;
    nou -> next = stiva -> next;
    stiva -> next = nou;
}

void pop(Nod *stiva){
    Nod *p = stiva ->next;
    stiva -> next = p -> next;
    free(p);
}

void afisare(Nod *stiva){
    Nod *p = stiva -> next;
    while(p){
        printf("|%c|\n", p->x);
        p = p->next;
    }
}

int main(){
    char x;
    Nod *s_round=creeaza();
    Nod *s_square=creeaza();
    Nod *s_brace=creeaza();

    while(scanf("%c",&x)>0){
        if(x=='(') push(s_round,x);
        else if(x=='[') push(s_square,x);
        else if(x=='{') push(s_brace,x);
        if(x==')') {
            if(s_round->next==NULL) {
                printf("Nu este corect!\n");
                return 1;
            }
            pop(s_round);
        }
        else if(x==']'){
            if(s_square->next==NULL) {
                printf("Nu este corect!\n");
                return 1;
            }
            pop(s_square);
        }
        else if(x=='}') {
            if(s_brace->next==NULL) {
                printf("Nu este corect!\n");
                return 1;
            }
            pop(s_brace);
        }
    }
    printf("Este corect\n");
    return 0;
}