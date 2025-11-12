#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define H 13

// Structură pentru nodurile din tabelul hash
typedef struct nod {
    char *cuv;
    struct nod *next;
} Nod;

// Structură pentru tabela hash
typedef struct {
    Nod *buckets[H];
} HashTable;

// Funcție pentru sortarea caracterelor dintr-un cuvânt
void sortWord(char *s) {
    int len = strlen(s);
    for (int i = 0; i < len - 1; i++) {
        for (int j = i + 1; j < len; j++) {
            if (s[i] > s[j]) {
                char temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }
}

// Funcție de dispersie bazată pe cuvântul sortat
int hash(char *s) {
    char sorted[strlen(s) + 1];
    strcpy(sorted, s);
    sortWord(sorted);

    int sum = 0;
    for (int i = 0; i < strlen(sorted); i++)
        sum += (i + 1) * sorted[i];

    return sum % H;
}

// Inițializare tabela hash
void initD(HashTable *d) {
    for (int i = 0; i < H; i++)
        d->buckets[i] = NULL;
}

// Inserare cuvânt în tabelul hash
void putD(HashTable *d, char *c) {
    int k = hash(c);
    Nod *pn = (Nod *)malloc(sizeof(Nod));
    pn->cuv = strdup(c);
    pn->next = d->buckets[k];
    d->buckets[k] = pn;
}

// Afișare anagrame grupate
void printAnagrams(HashTable *d) {
    for (int i = 0; i < H; i++) {
        Nod *p = d->buckets[i];
        if (p != NULL) {
            printf("Grup de anagrame: ");
            while (p != NULL) {
                printf("%s ", p->cuv);
                p = p->next;
            }
            printf("\n");
        }
    }
}

// Eliberare memorie tabelă hash
void freeD(HashTable *d) {
    for (int i = 0; i < H; i++) {
        Nod *p = d->buckets[i];
        while (p != NULL) {
            Nod *temp = p;
            p = p->next;
            free(temp->cuv);
            free(temp);
        }
    }
}

// Citire și procesare cuvinte din fișier
int main() {
    char numef[20], buf[128];
    HashTable d;
    FILE *f;

    printf("Introduceți numele fișierului: ");
    scanf("%s", numef);
    f = fopen(numef, "r");
    if (!f) {
        printf("Nu s-a putut deschide fișierul!\n");
        return 1;
    }

    initD(&d);

    while (fscanf(f, "%s", buf) > 0)
        putD(&d, buf);

    fclose(f);

    printAnagrams(&d);
    freeD(&d);  // Eliberăm memoria alocată

    return 0;
}
