#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Trie {
    int count; 
    int nrfii;
    struct Trie* child[26];
} Trie;


Trie* createNode() {
    Trie* node = (Trie*)malloc(sizeof(Trie));
    node->count = 0;
    node->nrfii = 0;
    for (int i = 0; i < 26; i++)
        node->child[i] = NULL;
    return node;
}


void insert(Trie* root, const char* word) {
    Trie* node = root;
    while (*word) {
        int index = *word - 'a';
        if (node->child[index] == NULL) {
            node->child[index] = createNode();
            node->nrfii++;
        }
        node = node->child[index];
        word++;
    }
    node->count++;
}

// **Funcția de căutare** - Returnează 1 dacă cuvântul există în Trie, altfel 0
int search(Trie* root, const char* word) {
    Trie* node = root;
    while (*word) {
        int index = *word - 'a';
        if (node->child[index] == NULL)
            return 0;
        node = node->child[index];
        word++;
    }
    return node->count > 0;
}

// **Funcția startsWith** - Verifică dacă există un cuvânt care începe cu un anumit prefix
int startsWith(Trie* root, const char* prefix) {
    Trie* node = root;
    while (*prefix) {
        int index = *prefix - 'a';
        if (node->child[index] == NULL)
            return 0;
        node = node->child[index];
        prefix++;
    }
    return 1;  // Dacă am ajuns la finalul prefixului, există cel puțin un cuvânt care începe cu el
}

// Eliberare memorie (freeTrie)
void freeTrie(Trie* root) {
    if (!root) return;
    for (int i = 0; i < 26; i++) {
        if (root->child[i])
            freeTrie(root->child[i]);
    }
    free(root);
}

// **Testare**
int main() {
    Trie* root = createNode();

    insert(root, "ana");
    insert(root, "anais");
    insert(root, "andrei");
    insert(root, "alina");

    printf("Căutare „ana”: %d\n", search(root, "ana"));       // 1
    printf("Căutare „maria”: %d\n", search(root, "maria"));   // 0
    printf("Prefix „an”: %d\n", startsWith(root, "an"));      // 1
    printf("Prefix „m”: %d\n", startsWith(root, "m"));        // 0

    freeTrie(root);
    return 0;
}
