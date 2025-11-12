#include <stdio.h>
#include <stdlib.h>

typedef struct stiva{
    int x;
    struct stiva *next;
}stiva;

stiva *init(){
    stiva *s;
    return s = NULL;   
}

stiva *push(stiva *s, int x){
    stiva *t;
    t = (stiva *)malloc(sizeof(stiva));
    t->x = x;
    t->next = s;
    return t;
}

stiva* pop(stiva *s){
    int x;
    stiva *t;
    if(s == NULL){
        printf("Stiva vida\n");
        return NULL;
    }
    x= s->x;
    t = s;
    s = s->next;
    free(t);
    return s;
}

void afisare(stiva *s)
{
    if (s == NULL) {
        printf("Stiva este vida.\n");
        return;
    }

    while (s != NULL) {
        printf("%d ", s->x);
        s = s->next;
    }
    printf("\n");
}


int main()
{
    int x;
    stiva *s;
    s = init();
    while(scanf("%d",&x) > 0)
        s = push(s,x);

    afisare(s);

    while( s != NULL)
        s = pop(s);
    return 0;
} 