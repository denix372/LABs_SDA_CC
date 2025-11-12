#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define H 13

typedef struct NodAdj {
    char *dest;
    struct NodAdj *next;
} NodAdj;

typedef struct Nod {
    char *cuv;
    NodAdj *adjList;
    struct Nod *next;
} Nod;

typedef Nod* Map[H];

int hash(char *s) {
    int i, sum = 0;
    for (i = 0; i < strlen(s); i++)
        sum += (i + 1) * s[i];
    return sum % H;
}

void initD(Map d) {
    for (int i = 0; i < H; i++)
        d[i] = NULL;
}

void putD(Map d, char *c) {
    int k = hash(c);
    Nod *newNod = (Nod*) malloc(sizeof(Nod));
    newNod->cuv = strdup(c);
    newNod->adjList = NULL;
    newNod->next = d[k];
    d[k] = newNod;
}

void addEdge(Map d, char *src, char *dest) {
    Nod *p = d[hash(src)];
    while (p != NULL && strcmp(p->cuv, src) != 0)
        p = p->next;
    if (p == NULL)
        return;
    
    NodAdj *newAdj = (NodAdj*) malloc(sizeof(NodAdj));
    newAdj->dest = strdup(dest);
    newAdj->next = p->adjList;
    p->adjList = newAdj;
}

void printD(Map d) {
    for (int i = 0; i < H; i++) {
        Nod *p = d[i];
        while (p != NULL) {
            printf("Nod: %s -> ", p->cuv);
            NodAdj *adj = p->adjList;
            while (adj != NULL) {
                printf("%s ", adj->dest);
                adj = adj->next;
            }
            printf("\n");
            p = p->next;
        }
    }
}

int dfsDetectCycle(Map d, char *start, Map visited, Map stack) {
    int k = hash(start);
    if (stack[k] != NULL)
        return 1;

    if (visited[k] != NULL)
        return 0;

    visited[k] = stack[k] = (Nod*) malloc(sizeof(Nod));

    Nod *p = d[k];
    while (p != NULL && strcmp(p->cuv, start) != 0)
        p = p->next;
    if (p == NULL)
        return 0;

    NodAdj *adj = p->adjList;
    while (adj != NULL) {
        if (dfsDetectCycle(d, adj->dest, visited, stack))
            return 1;
        adj = adj->next;
    }

    stack[k] = NULL;  
    return 0;
}

int main() {
    Map d, visited, stack;
    initD(d);
    initD(visited);
    initD(stack);

    putD(d, "A");
    putD(d, "B");
    putD(d, "C");
    putD(d, "D");

    addEdge(d, "A", "B");
    addEdge(d, "B", "C");
    addEdge(d, "C", "A");
    addEdge(d, "C", "D");

    printD(d);

    if (dfsDetectCycle(d, "A", visited, stack))
        printf("Ciclu detectat!\n");
    else
        printf("Nu există cicluri!\n");

    return 0;
}
