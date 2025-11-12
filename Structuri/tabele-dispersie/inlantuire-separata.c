#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 100

typedef struct Node {
    char *word;
    int count;
    struct Node *next; 
} Node;

typedef struct {
    Node **table;
    int size;
} Dictionary;

int hash(const char *s, int table_size) {
    int i, sum = 0;
    for (i = 0; s[i] != '\0'; i++)
        sum += (i + 1) * s[i];
    return sum % table_size;
}

Dictionary* createDictionary(int table_size) {
    Dictionary *dict = malloc(sizeof(Dictionary));
    dict->size = table_size;
    dict->table = calloc(table_size, sizeof(Node *));
    return dict;
}

Node* search(Dictionary *dict, const char *word) {
    int index = hash(word, dict->size);
    Node *current = dict->table[index];
    while(current != NULL) {
        if(strcmp(current->word, word) == 0)
            return current;
        current = current->next;
    }
    return NULL;
}

void put(Dictionary *dict, const char *word, int count) {
    int index = hash(word, dict->size);
    Node *node = search(dict, word);
    if (node != NULL) {
        node->count = count;
    } else {
        Node *newNode = malloc(sizeof(Node));
        newNode->word = strdup(word); 
        newNode->count = count;
        newNode->next = dict->table[index];
        dict->table[index] = newNode;
    }
}

int get(Dictionary *dict, const char *word) {
    Node *node = search(dict, word);
    return (node != NULL) ? node->count : 0;
}

void printDictionary(Dictionary *dict) {
    for (int i = 0; i < dict->size; i++) {
        Node *current = dict->table[i];
        while(current != NULL) {
            printf("%20s %4d\n", current->word, current->count);
            current = current->next;
        }
    }
}
 
void freeDictionary(Dictionary *dict) {
    for (int i = 0; i < dict->size; i++) {
        Node *current = dict->table[i];
        while(current != NULL) {
            Node *temp = current;
            current = current->next;
            free(temp->word);
            free(temp);
        }
    }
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

    while(fscanf(f, "%127s", buffer) != EOF) {
        int count = get(dict, buffer);
        put(dict, buffer, count + 1);
    }
    fclose(f);

    
    printDictionary(dict);

    freeDictionary(dict);
    return 0;
}
