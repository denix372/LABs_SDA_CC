
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//Metoda 2: Folosing arbore Treap (Tree + Heap)

// Structura unui nod Treap
typedef struct TreeNode {
    int elem;
    int priority; // Adăugăm un factor de prioritate
    struct TreeNode *lt, *rt;
} TreeNode, *TTree;

// Creare nod nou cu prioritate aleatorie
TreeNode* buildNod(int elem) {
    TreeNode* t = malloc(sizeof(TreeNode));
    t->elem = elem;
    t->priority = rand() % 100; // Generăm o prioritate între 0-99
    t->lt = t->rt = NULL;
    return t;
}

// Rotație dreapta
TreeNode* rotateRight(TreeNode* y) {
    TreeNode* x = y->lt;
    y->lt = x->rt;
    x->rt = y;
    return x;
}

// Rotație stânga
TreeNode* rotateLeft(TreeNode* x) {
    TreeNode* y = x->rt;
    x->rt = y->lt;
    y->lt = x;
    return y;
}

// Inserare nod cu echilibrare pe priorități
TreeNode* insertNod(TreeNode* root, int elem) {
    if (!root) return buildNod(elem);

    if (elem < root->elem) {
        root->lt = insertNod(root->lt, elem);
        if (root->lt->priority > root->priority) root = rotateRight(root);
    } else {
        root->rt = insertNod(root->rt, elem);
        if (root->rt->priority > root->priority) root = rotateLeft(root);
    }
    return root;
}

// Ștergere nod cu echilibrare
TreeNode* deleteNod(TreeNode* root, int elem) {
    if (!root) return NULL;

    if (elem < root->elem)
        root->lt = deleteNod(root->lt, elem);
    else if (elem > root->elem)
        root->rt = deleteNod(root->rt, elem);
    else {
        if (!root->lt) {
            TreeNode* temp = root->rt;
            free(root);
            return temp;
        }
        if (!root->rt) {
            TreeNode* temp = root->lt;
            free(root);
            return temp;
        }
        
        // Reechilibrare prin rotații
        if (root->lt->priority > root->rt->priority) {
            root = rotateRight(root);
            root->rt = deleteNod(root->rt, elem);
        } else {
            root = rotateLeft(root);
            root->lt = deleteNod(root->lt, elem);
        }
    }
    return root;
}

// Traversare inordine
void inOrder(TreeNode* root) {
    if (root) {
        inOrder(root->lt);
        printf("%d(%d) ", root->elem, root->priority);
        inOrder(root->rt);
    }
}

// Testare arbore Treap
int main() {
    srand(time(NULL)); // Inițializăm generatorul de numere aleatorii
    TTree root = NULL;
    int values[] = {10, 20, 30, 40, 50, 25};
    for (int i = 0; i < 6; i++)
        root = insertNod(root, values[i]);

    printf("Arbore Treap in ordine (prioritate între paranteze): ");
    inOrder(root);
    printf("\n");

    root = deleteNod(root, 30); // Ștergem 30 și reechilibrăm arborele

    printf("Arbore Treap după ștergerea lui 30: ");
    inOrder(root);
    printf("\n");

    return 0;
}
