#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structura Trie
typedef struct Trie {
    int count;       // Indică numărul de apariții ale unui cuvânt
    int nrfii;       // Numărul de copii nenuli
    struct Trie* child[26]; // Copii pentru fiecare literă din alfabet
} Trie;

// Crearea unui nod nou
Trie* createNode() {
    Trie* node = (Trie*)malloc(sizeof(Trie));
    node->count = 0;
    node->nrfii = 0;
    for (int i = 0; i < 26; i++)
        node->child[i] = NULL;
    return node;
}

// Inserare cuvânt în Trie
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
    node->count++; // Marcăm finalul cuvântului
}

// Căutare cuvânt în Trie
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

// Ștergere cuvânt din Trie
int delete(Trie* root, const char* word) {
    if (!root) return 0;
    Trie* node = root;
    Trie* stack[strlen(word)];
    int level = 0;

    while (*word) {
        int index = *word - 'a';
        if (node->child[index] == NULL) return 0;
        stack[level++] = node;
        node = node->child[index];
        word++;
    }

    if (node->count > 0)
        node->count--;

    if (node->count == 0 && node->nrfii == 0) {
        for (int i = level - 1; i >= 0; i--) {
            int index = *(word - (level - i)) - 'a';
            free(stack[i]->child[index]);
            stack[i]->child[index] = NULL;
            stack[i]->nrfii--;
            if (stack[i]->count > 0 || stack[i]->nrfii > 0)
                break;
        }
    }
    return 1;
}

// Eliberare memorie
void freeTrie(Trie* root) {
    if (!root) return;
    for (int i = 0; i < 26; i++) { 
        if (root->child[i])
            freeTrie(root->child[i]);
    }
    free(root);
}

// Testare
int main() {
    Trie* root = createNode();

    insert(root, "ana");
    insert(root, "anais");
    insert(root, "andrei");
    insert(root, "alina");

    printf("Căutare „ana”: %d\n", search(root, "ana"));   // 1
    printf("Căutare „maria”: %d\n", search(root, "maria")); // 0

    printf("Ștergem „ana”... %s\n", delete(root, "ana") ? "Succes" : "Eșec");
    printf("Căutare „ana” după ștergere: %d\n", search(root, "ana")); // 0

    freeTrie(root);
    return 0;
}
