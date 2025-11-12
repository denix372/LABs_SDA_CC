#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 100

typedef struct {
    char *word;
    int count;
} Entry;

typedef struct {
    Entry *table;
    int size;
} Dictionary;

int hash1(const char *s, int table_size) {
    int i, sum = 0;
    for (i = 0; s[i] != '\0'; i++)
        sum += (i + 1) * s[i];
    return sum % table_size;
}

int hash2(const char *s, int table_size) {
    int i, sum = 0;
    for (i = 0; s[i] != '\0'; i++)
        sum += s[i];
    return 1 + (sum % (table_size - 1));
}

Dictionary* createDictionary(int table_size) {
    Dictionary *dict = malloc(sizeof(Dictionary));
    dict->size = table_size;
    dict->table = calloc(table_size, sizeof(Entry));
    return dict;
}

void put(Dictionary *dict, const char *word) {
    int h1_val = hash1(word, dict->size);
    int h2_val = hash2(word, dict->size);
    
    for (int i = 0; i < dict->size; i++) {
        int idx = (h1_val + i * h2_val) % dict->size;

        if (dict->table[idx].word == NULL) {
            dict->table[idx].word = strdup(word);
            dict->table[idx].count = 1;
            return;
        }
        
        if (strcmp(dict->table[idx].word, word) == 0) {
            dict->table[idx].count++;
            return;
        }
    }
    
    fprintf(stderr, "Dictionarul este plin, nu se poate insera cuvantul %s\n", word);
}

int get(Dictionary *dict, const char *word) {
    int h1_val = hash1(word, dict->size);
    int h2_val = hash2(word, dict->size);
    
    for (int i = 0; i < dict->size; i++) {
        int idx = (h1_val + i * h2_val) % dict->size;
        if (dict->table[idx].word == NULL)
            return 0; 
        if (strcmp(dict->table[idx].word, word) == 0)
            return dict->table[idx].count;
    }
    return 0;
}

void printDictionary(Dictionary *dict) {
    for (int i = 0; i < dict->size; i++)
        if (dict->table[i].word != NULL) 
            printf("%20s %4d\n", dict->table[i].word, dict->table[i].count);
}

void freeDictionary(Dictionary *dict) {
    for (int i = 0; i < dict->size; i++) 
        if (dict->table[i].word != NULL) 
            free(dict->table[i].word);

    free(dict->table);
    free(dict);
}

int main() {
    char filename[128], buffer[128];
    FILE *f;

    printf("Introduceti numele fisierului: ");
    scanf("%127s", filename);

    f = fopen(filename, "r");
    if (f == NULL) {
        fprintf(stderr, "Nu s-a putut deschide fisierul %s\n", filename);
        return 1;
    }

    Dictionary *dict = createDictionary(TABLE_SIZE);

    while (fscanf(f, "%127s", buffer) != EOF)
        put(dict, buffer);

    printDictionary(dict);
    freeDictionary(dict);
    fclose(f);
    return 0;
}
