#include <stdio.h>
#include <stdlib.h>


typedef struct stiva {
    int *x;
    int top;
    int maxsize;
} stiva;

void init(stiva *s, int maxsize)
{
    int *nou;
    nou = (int *)(malloc(sizeof(int)));

    if(nou == NULL)
    {
        printf("Eroare\n");
        exit(1);
    }

    s->x = nou;
    s->maxsize= maxsize;
    s->top=-1;
}

void push(stiva *s, int x)
{
    if( s->top >= s->maxsize-1)
    {
        printf("Stiva e plina\n");
        exit(1);
    }
    s->x[ ++s->top] = x;
}

int pop(stiva *s)
{
    if(s->top<0)
    {
        printf("Stiva e goala\n");
        exit(1);
    }
    return s->x[s->top--];
}

void ElimS(stiva *s)
{
    free(s->x);
    s->x= NULL;
    s->maxsize= 0;
    s->top=-1;
}

void afisare(stiva s)
{
    for (int i = s.top; i >= 0; i--) {
        printf("%d ", s.x[i]);
    }
    printf("\n");
}


int main()
{
    int x, max;
    stiva s;
    scanf("%d",&max);
    init(&s,max);

    while(scanf("%d",&x)>0)
        push(&s,x);

    afisare(s);

    while(s.top >=0)
        pop(&s);
    ElimS(&s);
    
}

