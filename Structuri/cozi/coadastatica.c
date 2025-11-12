#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *x;
    int front, count;
    int maxSize;
}Coada;

void init(Coada *q, int maxSize)
{
    int *nou;
    nou= malloc(sizeof(int));
    q->x=nou;
    q->maxSize=maxSize;
    q->front=0;
    q->count=0;
}

void enqueue(Coada *q,int x)
{
    int maxnou;
    if( q->count >= q->maxSize)
    {
        printf("Coada plina\n");
        exit(1);
    }
    maxnou= (q->front + q->count) % q->maxSize;
    q->x[maxnou]=x;
    q->count++;
}

int dequeue(Coada *q)
{
    int old;
    if(q->count <=0)
    {
        printf("Coada goala\n");
        exit(1);
    }
    old= q->x[q->front];
    q->front++;
    q->front %= q->maxSize;
    q->count--;
    return old;
}

void afisare(Coada q)
{
    for(int i=0;i<q.count;i++)
        printf("%d ",q.x[i]);
    printf("\n");
}

int main()
{
    int x,max;
    Coada q;
    scanf("%d",&max);
    init(&q,max);

    while(scanf("%d",&x)>0)
        enqueue(&q,x);

    afisare(q);

    while( q.count >0)
        x=dequeue(&q);
    return 0;
}