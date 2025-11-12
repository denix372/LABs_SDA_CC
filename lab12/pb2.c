#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define H 100

typedef struct {
    char *cuv;
    int nr;
} Entry;

Entry tabela[H];

int hash1(const char *s) {
    unsigned int sum = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        sum += (i + 1) * ((unsigned char)s[i]);
    }
    return sum % H;
}

int hash2(const char *s) {
    unsigned int sum = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        sum += ((unsigned char)s[i]);
    }
    return (sum % (H - 1)) + 1; // Asigură un pas diferit de zero
}

void putD(const char *c) {
    int k = hash1(c);
    int step = hash2(c);
    int start = k;

    while (tabela[k].cuv != NULL) {
        if (strcmp(tabela[k].cuv, c) == 0) {
            tabela[k].nr++;
            return;
        }
        k = (k + step) % H;
        if (k == start) {
            printf("Tabela de dispersie este plina!\n");
            exit(1);
        }
    }
    tabela[k].cuv = strdup(c);
    tabela[k].nr = 1;
}

void printD() {
    for (int i = 0; i < H; i++) {
        if (tabela[i].cuv != NULL)
            printf("[%2d] %s  : %d\n", i, tabela[i].cuv, tabela[i].nr);
    }
}

int main() {
    FILE *f;
    char numef[1000], buf[128];
    printf("Introduceti numele fisierului: ");
    scanf("%s", numef);
    f = fopen(numef, "r");
    if (!f) {
        printf("Eroare la deschiderea fisierului\n");
        return 1;
    }

    while (fscanf(f, "%s", buf) == 1) {
        putD(buf);
    }
    fclose(f);

    printD();

    return 0;
}
