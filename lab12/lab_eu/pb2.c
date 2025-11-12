//Dubla dispersie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define H 1000  // Dimensiunea tabelei de dispersie
#define PRIME 7 // Un număr prim pentru calcularea pasului de deplasare

typedef struct {
    char *cuv;
    int nr;
} Nod;

Nod tabela[H];  
int ocupat[H] = {0};  

// Prima funcție de dispersie
int hash1(char *s) {
    int sum = 0;
    for (int i = 0; i < strlen(s); i++)
        sum += (i + 1) * s[i];
    return sum % H;
}

// A doua funcție de dispersie (pentru pasul de deplasare)
int hash2(char *s) {
    int sum = 0;
    for (int i = 0; i < strlen(s); i++)
        sum += s[i];
    return sum % H;
}

// Inițializare tabelă
void initD() {
    for (int i = 0; i < H; i++) {
        tabela[i].cuv = NULL;
        tabela[i].nr = 0;
        ocupat[i] = 0;
    }
}

// Inserare cu dubla dispersie
void putD(char *c, int nr) {
    int k = hash1(c);
    int stepSize = PRIME - (hash2(c) % PRIME); // Calcul pas de deplasare

    while (ocupat[k]) { // Dacă celula este ocupată, aplicăm pasul de sondaj
        k = (k + stepSize) % H;
    }

    tabela[k].cuv = strdup(c);
    tabela[k].nr = nr;
    ocupat[k] = 1;
}

// Căutare cu dubla dispersie
int getD(char *c) {
    int k = hash1(c);
    int stepSize = PRIME - (hash2(c) % PRIME); 

    while (ocupat[k]) {
        if (strcmp(tabela[k].cuv, c) == 0)
            return tabela[k].nr;
        k = (k + stepSize) % H;
    }
    return 0;
}

// Afișare tabelă
void printD() {
    for (int i = 0; i < H; i++)
        if (ocupat[i])
            printf("%20s %4d\n", tabela[i].cuv, tabela[i].nr);
}

// Citire și procesare fișier
int main() {
    char numef[20], buf[128];
    FILE *f;

    printf("Introduceti numele fisierului: ");
    scanf("%s", numef);
    f = fopen(numef, "r");
    if (!f) {
        printf("Eroare la deschiderea fișierului!\n");
        return 1;
    }

    initD();
    while (fscanf(f, "%s", buf) > 0) {
        int nra = getD(buf);
        putD(buf, nra + 1);
    }
    fclose(f);
    printD();
    
    return 0;
}
