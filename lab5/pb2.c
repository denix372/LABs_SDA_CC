#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct stiva{
    char text[50];
    struct stiva *next;
}stiva;

stiva *init()
{
    stiva *s;
    return s = NULL;
}

stiva *push(stiva *s, char *text)
{
    stiva *t;
    t = malloc(sizeof(stiva));
    strcpy(t->text,text);
    t->next = s;
    return t;
}

stiva *pop(stiva *s)
{
    char *text;
    stiva *t;
    if(s==NULL)
    {
        printf("Stiva vida\n");
        return NULL;
    }
    strcpy(text,s->text);
    t = s;
    s = s->next;
    free(t);
    return s;
}
void afisare_recursiv(stiva *s)
{
    if (s == NULL) 
        return;

    afisare_recursiv(s->next); 
    printf("%s ", s->text);    
}

void afisare(stiva *s)
{
    if (s == NULL) {
        printf("Nimic scris\n");
        return;
    }

    afisare_recursiv(s);
    printf("\n");
}


int main()
{
    char text[50];
    stiva *s=init();
    while(scanf("%s",text))
    {
        s=push(s,text);
        if(strstr(text,"undo")){
            s=pop(s);
            s=pop(s);
        }
        if(strstr(text,"stop")) break;
        printf("Istoricul de pana acm:\n");
        afisare(s);
    }
    return 0;
}