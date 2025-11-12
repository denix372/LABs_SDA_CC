#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structura Trie
typedef struct Trie {
    int count;      // numărul de cuvinte care trec prin acest nod (adică, care au prefixul respectiv)
    int nrfii;      // numărul de copii nenuli
    struct Trie* child[26];
} Trie;

// Iniţializare (init)
Trie* initTrie() {
    Trie *node = (Trie*)malloc(sizeof(Trie));
    node->count = 0;
    node->nrfii = 0;
    for (int i = 0; i < 26; i++)
        node->child[i] = NULL;
    return node;
}

// Inserare: parcurgem literele cuvântului și la fiecare pas, dacă nodul corespunzător literei nu există, îl creăm
// apoi se incrementează count la nodul parcurs.
void insertTrie(Trie *root, const char *word) {
    Trie *node = root;
    while (*word) {
        int idx = *word - 'a';
        if (node->child[idx] == NULL) {
            node->child[idx] = initTrie();
            node->nrfii++;
        }
        node = node->child[idx];
        node->count++;  // actualizăm numărul de cuvinte care trec prin acest prefix
        word++;
    }
}

// Obţine frecvenţa unui prefix: parcurgem nodurile conform literelor prefixului
int getPrefixFreq(Trie *root, const char *prefix) {
    Trie *node = root;
    while (*prefix) {
        int idx = *prefix - 'a';
        if (node->child[idx] == NULL)
            return 0;
        node = node->child[idx];
        prefix++;
    }
    return node->count;
}

// Ştergere: elimină o apariţie a unui cuvânt din trie (actualizează count-ul pe tot parcursul, apoi eliberează
// nodurile care devin „inutilizate”). Folosim un vector (stack) pentru a reţine nodurile parcurse.
int deleteTrie(Trie *root, const char *word) {
    int len = strlen(word);
    Trie *stack[len+1];  // vom memora nodul de rădăcină şi apoi pe cel de la fiecare literă
    int indices[len];    // memorăm indexul folosit la fiecare pas
    stack[0] = root;
    Trie *node = root;
    for (int i = 0; i < len; i++) {
        int idx = word[i] - 'a';
        if (node->child[idx] == NULL)
            return 0; // cuvântul nu există
        node = node->child[idx];
        stack[i+1] = node;
        indices[i] = idx;
    }
    // Dacă cuvântul există, scădem 1 din count la fiecare nod aflat pe drum
    if (stack[len]->count < 1)
        return 0;
    for (int i = 1; i <= len; i++) {
        stack[i]->count--;
    }
    // Ştergem din memorie nodurile care nu mai sunt necesare
    for (int i = len; i >= 1; i--) {
        Trie *cur = stack[i];
        Trie *parent = stack[i-1];
        int idx = indices[i-1];
        // Verificăm dacă nodul curent are vreun copil
        int hasChild = 0;
        for (int j = 0; j < 26; j++) {
            if (cur->child[j] != NULL) {
                hasChild = 1;
                break;
            }
        }
        if (!hasChild && cur->count == 0) {
            free(cur);
            parent->child[idx] = NULL;
            parent->nrfii--;
        } else {
            break;
        }
    }
    return 1;
}

// Eliberare memorie (free)
void freeTrie(Trie *root) {
    if (root == NULL)
        return;
    for (int i = 0; i < 26; i++) {
        if (root->child[i])
            freeTrie(root->child[i]);
    }
    free(root);
}

#define MAX_WORDS 1000
#define MAX_LENGTH 101

// Programul principal
// Pentru un input cu N şi K (de exemplu: 4 3) şi apoi N cuvinte,
// se vor afișa N linii cu K+1 numere (pentru prefixe de lungime 1, 2, …, K+1),
// unde pentru un cuvânt se scade 1 din frecvenţa prefixului (excluzînd apariţia lui).
int main(){
    int N, K;
    // Citim N şi K; conform exemplului, K=3 (iar outputul va avea 4 coloane: prefix de lungime 1…4)
    scanf("%d %d", &N, &K);
    char words[MAX_WORDS][MAX_LENGTH];
    Trie *root = initTrie();
    
    // Citim şi inserăm cuvintele în trie
    for (int i = 0; i < N; i++) {
        scanf("%s", words[i]);
        insertTrie(root, words[i]);
    }
    
    // Pentru fiecare cuvânt, pentru fiecare prefix de lungime j (1 ≤ j ≤ K+1):
    // dacă cuvântul nu are j litere se afişează 0,
    // altfel se obţine frecvenţa prefixului prin getPrefixFreq() şi se scade 1 (pentru cuvântul curent)
    for (int i = 0; i < N; i++){
        int len = strlen(words[i]);
        for (int j = 1; j <= K+1; j++){
            if (j > len) {
                printf("0");
            } else {
                char prefix[MAX_LENGTH];
                strncpy(prefix, words[i], j);
                prefix[j] = '\0';
                int freq = getPrefixFreq(root, prefix);
                // Excludem cuvântul curent dacă acesta contribuie la frecvenţă
                printf("%d", freq - 1);
            }
            if (j <= K)
                printf(" ");
        }
        printf("\n");
    }
    
    freeTrie(root);
    return 0;
}
