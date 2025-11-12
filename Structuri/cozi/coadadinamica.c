#include <stdio.h>
#include <stdlib.h>

typedef struct Nod {
    int x;
    struct Nod* next;
} Nod;

typedef struct Coada {
    Nod *front, *rear;
} Coada;

Coada init(){
    Coada q;
    q.front = q.rear = NULL;
    return q;
}

Coada enqueue(Coada q, int x)
{
    Nod *p;
    p= malloc(sizeof(Nod));

    p->x=x;
    p->next=NULL;
    if(q.front==NULL)
        q.front=q.rear=p;
    else
    {
        q.rear->next=p;
        q.rear=p;
    }
    return q;
}

Coada dequeue(Coada q)
{
    Nod *p;
    int x;
    if(q.front == NULL){
        printf("Coada vida\n");
        exit(1);
    }
    x = q.front->x;

    if(q.front==q.rear)
    {
        free(q.front);
        q.front= q.rear= NULL;
    }
    else
    {
        p = q.front;
        q.front= q.front->next;
        free(p);
    }
    return q;
}

void afisare(Coada q)
{
    Nod* p = q.front;
    while (p != NULL) {
        printf("%d ", p->x);
        p = p->next;
    }
    printf("\n");
}


int main()
{
    int x;
    Coada q;
    q= init();
    
    while(scanf("%d",&x)>0)
        q = enqueue(q,x);
    afisare(q);

    while(q.front!=NULL)
        q = dequeue(q);
    return 0;
}