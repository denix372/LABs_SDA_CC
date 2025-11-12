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

void push(Nod *lista, int x) {
    Nod *nou = malloc(sizeof(Nod));
    nou->x = x;
    nou->next = lista->next;
    lista->next = nou;
}

int pop(Nod *lista) {
    if (lista->next == NULL) {
        printf("Stiva este goală\n");
        return -1;
    }

    Nod *p = lista->next;
    int rez = p->x;
    lista->next = p->next;
    free(p);
    return rez;
}

int sumaMaximaSubsir(int arr[], int n) {
    Nod *stiva = creeaza();  
    int sumaMaxima = arr[0];
    int sumaCurenta = 0;

    for (int i = 0; i < n; i++) {
        sumaCurenta += arr[i];
        push(stiva, sumaCurenta);  

        if (sumaCurenta > sumaMaxima) 
            sumaMaxima = sumaCurenta; 

        if (sumaCurenta < 0) 
            sumaCurenta = 0;
    }

    while (stiva->next != NULL)
        pop(stiva);
    free(stiva);

    return sumaMaxima;
}

int main() {
    int n;
    printf("Introdu dimensiunea vectorului: ");
    scanf("%d", &n);

    int arr[n];
    printf("Introdu elementele vectorului:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    int rezultat = sumaMaximaSubsir(arr, n);
    printf("Suma maxima a unui subșir continuu este: %d\n", rezultat);

    return 0;
}
