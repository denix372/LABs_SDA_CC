#include <stdio.h>
#include <stdlib.h>

//Metoda 2: Folosind un arbore Red-Black tree

typedef enum {RED, BLACK} Color;

// Structura unui nod Red-Black
typedef struct TreeNode {
    int elem;
    Color color;
    struct TreeNode *lt, *rt, *parent;
} TreeNode, *TTree;

// Creare nod nou
TreeNode* buildNod(int elem, Color color, TreeNode* parent) {
    TreeNode* t = malloc(sizeof(TreeNode));
    t->elem = elem;
    t->color = color;
    t->lt = t->rt = NULL;
    t->parent = parent;
    return t;
}

// Rotație dreapta
TreeNode* rotateRight(TreeNode* root, TreeNode* y) {
    TreeNode* x = y->lt;
    y->lt = x->rt;
    if (x->rt) x->rt->parent = y;
    x->parent = y->parent;
    if (!y->parent) root = x;
    else if (y == y->parent->lt) y->parent->lt = x;
    else y->parent->rt = x;
    x->rt = y;
    y->parent = x;
    return root;
}

// Rotație stânga
TreeNode* rotateLeft(TreeNode* root, TreeNode* x) {
    TreeNode* y = x->rt;
    x->rt = y->lt;
    if (y->lt) y->lt->parent = x;
    y->parent = x->parent;
    if (!x->parent) root = y;
    else if (x == x->parent->lt) x->parent->lt = y;
    else x->parent->rt = y;
    y->lt = x;
    x->parent = y;
    return root;
}

// Reparare după inserare
TreeNode* fixInsert(TreeNode* root, TreeNode* z) {
    while (z->parent && z->parent->color == RED) {
        TreeNode* grandParent = z->parent->parent;
        if (z->parent == grandParent->lt) {
            TreeNode* uncle = grandParent->rt;
            if (uncle && uncle->color == RED) {
                z->parent->color = BLACK;
                uncle->color = BLACK;
                grandParent->color = RED;
                z = grandParent;
            } else {
                if (z == z->parent->rt) {
                    z = z->parent;
                    root = rotateLeft(root, z);
                }
                z->parent->color = BLACK;
                grandParent->color = RED;
                root = rotateRight(root, grandParent);
            }
        } else {
            TreeNode* uncle = grandParent->lt;
            if (uncle && uncle->color == RED) {
                z->parent->color = BLACK;
                uncle->color = BLACK;
                grandParent->color = RED;
                z = grandParent;
            } else {
                if (z == z->parent->lt) {
                    z = z->parent;
                    root = rotateRight(root, z);
                }
                z->parent->color = BLACK;
                grandParent->color = RED;
                root = rotateLeft(root, grandParent);
            }
        }
    }
    root->color = BLACK;
    return root;
}

// Inserare echilibrată
TreeNode* insertNod(TreeNode* root, int key) {
    TreeNode* newNode = buildNod(key, RED, NULL);
    TreeNode* y = NULL, *x = root;

    while (x) {
        y = x;
        if (key < x->elem) x = x->lt;
        else x = x->rt;
    }

    newNode->parent = y;
    if (!y) root = newNode;
    else if (key < y->elem) y->lt = newNode;
    else y->rt = newNode;

    return fixInsert(root, newNode);
}

// **Ștergere nod cu reparare**
TreeNode* deleteNod(TreeNode* root, int key) {
    // 1. Găsim nodul de șters
    TreeNode* z = root;
    while (z && z->elem != key) {
        if (key < z->elem) z = z->lt;
        else z = z->rt;
    }
    if (!z) return root; // Nodul nu există

    // 2. Eliminare nod - cazuri standard
    if (!z->lt || !z->rt) { // Are cel mult un copil
        TreeNode* temp = z->lt ? z->lt : z->rt;
        if (!temp) { // Nod fără copii (frunză)
            temp = z;
            z = NULL;
        } else { // Are un singur copil
            *z = *temp; // Copiem informația
        }
        free(temp);
    } else { // Are doi copii
        TreeNode* minRight = z->rt;
        while (minRight->lt) minRight = minRight->lt;
        z->elem = minRight->elem;
        root = deleteNod(root, minRight->elem);
    }

    // 3. Reparare arbore după ștergere (doar dacă nodul eliminat era negru)
    if (!z || z->color == RED) return root;
    
    TreeNode* x = z;
    while (x != root && (!x || x->color == BLACK)) {
        TreeNode* sibling;
        if (x == x->parent->lt) {
            sibling = x->parent->rt;
            if (sibling->color == RED) {
                sibling->color = BLACK;
                x->parent->color = RED;
                root = rotateLeft(root, x->parent);
                sibling = x->parent->rt;
            }
            if ((!sibling->lt || sibling->lt->color == BLACK) && (!sibling->rt || sibling->rt->color == BLACK)) {
                sibling->color = RED;
                x = x->parent;
            } else {
                if (!sibling->rt || sibling->rt->color == BLACK) {
                    sibling->lt->color = BLACK;
                    sibling->color = RED;
                    root = rotateRight(root, sibling);
                    sibling = x->parent->rt;
                }
                sibling->color = x->parent->color;
                x->parent->color = BLACK;
                sibling->rt->color = BLACK;
                root = rotateLeft(root, x->parent);
                x = root;
            }
        } else { 
            // Caz simetric pentru fratele din stânga
        }
    }

    if (x) x->color = BLACK;
    return root;
}

// Traversare inordine
void inOrder(TreeNode* root) {
    if (root) {
        inOrder(root->lt);
        printf("%d(%s) ", root->elem, root->color == RED ? "R" : "B");
        inOrder(root->rt);
    }
}

// Test Red-Black Tree cu inserare și ștergere
int main() {
    TTree root = NULL;
    int values[] = {10, 20, 30, 40, 50, 25};
    for (int i = 0; i < 6; i++)
        root = insertNod(root, values[i]);

    printf("Arbore inainte de stergere: ");
    inOrder(root);
    printf("\n");

    root = deleteNod(root, 30); // Ștergem 30 și echilibrăm arborele

    printf("Arbore dupa stergere: ");
    inOrder(root);
    printf("\n");

    return 0;
}
