#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct Treap_node {
    char *key;
    int priority;
    struct Treap_node *left, *right, *parent;
    int nr_nodes;
}Treap_node;

typedef struct hashtable {
    struct Treap_node **Table;  // vector de nod*, initial toate sunt NULL
    int nr_buckets;
    int (*hfunc)(char *);
    int size;  // cate elemente avem in hashtable
} hashtable;

// Crează un nou nod în Treap
Treap_node *buildNode(char *key) {
    Treap_node *node = (Treap_node*)malloc(sizeof(Treap_node));
    node->key = strdup(key);
    node->priority = rand();
    node->left = node->right = NULL;
    return node;
}

// Rotație la dreapta
Treap_node *rotateRight(Treap_node *y) {
    Treap_node *x = y->left;
    y->left = x->right;
    x->right = y;
    return x;
}

// Rotație la stânga
Treap_node *rotateLeft(Treap_node *x) {
    Treap_node *y = x->right;
    x->right = y->left;
    y->left = x;
    return y;
}

// Inserare în Treap
Treap_node *insertTreap(Treap_node *root, char *key) {
    if (!root) return buildNode(key);

    if (strcmp(key, root->key) < 0) {
        root->left = insertTreap(root->left, key);
        if (root->left->priority > root->priority)
            root = rotateRight(root);
    } else {
        root->right = insertTreap(root->right, key);
        if (root->right->priority > root->priority)
            root = rotateLeft(root);
    }
    return root;
}

// Ștergere din Treap
Treap_node *deleteTreap(Treap_node *root, char *key) {
    if (!root) return NULL;

    if (strcmp(key, root->key) < 0)
        root->left = deleteTreap(root->left, key);
    else if (strcmp(key, root->key) > 0)
        root->right = deleteTreap(root->right, key);
    else {
        if (!root->left) {
            Treap_node *temp = root->right;
            free(root->key);
            free(root);
            return temp;
        } else if (!root->right) {
            Treap_node *temp = root->left;
            free(root->key);
            free(root);
            return temp;
        }

        if (root->left->priority > root->right->priority)
            root = rotateRight(root);
        else
            root = rotateLeft(root);
        root = deleteTreap(root, key);
    }
    return root;
}

// Căutare în Treap
int findTreap(Treap_node *root, char *key) {
    if (!root) return 0;
    if (strcmp(key, root->key) == 0) return 1;
    return (strcmp(key, root->key) < 0) ? findTreap(root->left, key) : findTreap(root->right, key);
}

// Eliberare memorie Treap
void freeTreap(Treap_node *root) {
    if (!root) return;
    freeTreap(root->left);
    freeTreap(root->right);
    free(root->key);
    free(root);
}

int hash_function(char *s) {
    int i, sum = 0;
    for(i= 0; i < strlen(s); i++)
        sum += s[i]*(i+1);
    return sum;
}

hashtable *init_hash(int (*func)(char*) , int n) {
    hashtable *h = malloc(sizeof(hashtable));
    h->nr_buckets = 0;
    h->size = n;
    h->hfunc = func;
    h->Table = malloc(sizeof(Treap_node *) * h->size);
    int i;
    for(i = 0; i < h->size ; i++)
        h->Table[i] = NULL;
    return h;
}


void insert(hashtable *h, char *s) {
    int index = h->hfunc(s) % h->size;
    h->Table[index] = insertTreap(h->Table[index], s);
}

int find(hashtable *h, char *s) {
    int index = h->hfunc(s) % h->size;
    return findTreap(h->Table[index], s);
}

void remove_element(hashtable *h, char *s) {
    int index = h->hfunc(s) % h->size;
    h->Table[index] = deleteTreap(h->Table[index], s);
}

void free_hash_table(hashtable *h) {
    for (int i = 0; i < h->size; i++)
        freeTreap(h->Table[i]);  // Eliberăm fiecare Treap
    free(h->Table);
    free(h);
}

int main(){
    srand(time(NULL));
    hashtable *ht = init_hash(hash_function, 50);

    insert(ht, "abc");
    insert(ht, "def");
    insert(ht, "ghi");
    insert(ht, "xyz");

    // Verificăm dacă există elementele
    printf("Există 'abc': %s\n", find(ht, "abc") ? "Da" : "Nu");
    printf("Există 'xyz': %s\n", find(ht, "xyz") ? "Da" : "Nu");
    printf("Există 'uvw': %s\n", find(ht, "uvw") ? "Da" : "Nu");

    // Ștergem un element
    remove_element(ht, "abc");
    printf("După ștergere, există 'abc': %s\n", find(ht, "abc") ? "Da" : "Nu");

    // Eliberăm memoria
    free_hash_table(ht);
    return 0;
}