#include <stdio.h>
#include <stdlib.h>

typedef struct Nod {
    int x;
    struct Nod *next;
} Nod;

Nod *creeaza() {
    Nod *dummy = malloc(sizeof(Nod));
    dummy->next = NULL;
    return dummy;
}

void push(Nod *stiva, int x) {
    Nod *nou = malloc(sizeof(Nod));
    nou->x = x;
    nou->next = stiva->next;
    stiva->next = nou;
}

int pop(Nod *stiva) {
    if (stiva->next == NULL) {
        printf("Stiva este goală\n");
        return -1;
    }
    Nod *p = stiva->next;
    int rez = p->x;
    stiva->next = p->next;
    free(p);
    return rez;
}

int is_empty(Nod *stiva) {
    return stiva->next == NULL;
}

typedef struct Queue {
    Nod *stiva1;
    Nod *stiva2;
} Queue;

Queue *creeaza_coada() {
    Queue *coada = malloc(sizeof(Queue));
    coada->stiva1 = creeaza();
    coada->stiva2 = creeaza();
    return coada;
}

void enqueue(Queue *coada, int x) {
    push(coada->stiva1, x);
}

int dequeue(Queue *coada) {
    if (is_empty(coada->stiva2)) {
        while (!is_empty(coada->stiva1)) {
            int val = pop(coada->stiva1);
            push(coada->stiva2, val);
        }
    }
    return pop(coada->stiva2);
}

int is_empty_queue(Queue *coada) {
    return is_empty(coada->stiva1) && is_empty(coada->stiva2);
}

void free_queue(Queue *coada) {
    while (!is_empty(coada->stiva1)) {
        pop(coada->stiva1);
    }
    while (!is_empty(coada->stiva2)) {
        pop(coada->stiva2);
    }
    free(coada->stiva1);
    free(coada->stiva2);
    free(coada);
}

void afisare(Queue *coada) {
    printf("Elementele din coadă:\n");
    if (!is_empty(coada->stiva2)) {
        Nod *p = coada->stiva2->next;
        while (p != NULL) {
            printf("%d ", p->x);
            p = p->next;
        }
    }
    if (!is_empty(coada->stiva1)) {
        Nod *p = coada->stiva1->next;
        while (p != NULL) {
            printf("%d ", p->x);
            p = p->next;
        }
    }
    printf("\n");
}

int main() {
    Queue *coada = creeaza_coada();
    int x;
    enqueue(coada,0);
    while(scanf("%d",&x)>0)
        enqueue(coada, x);
    dequeue(coada);

    afisare(coada);

    printf("Element eliminat: %d\n", dequeue(coada));
    afisare(coada);

    enqueue(coada, 4);
    afisare(coada);

    printf("Element eliminat: %d\n", dequeue(coada));
    afisare(coada);

    free_queue(coada);

    return 0;
}
