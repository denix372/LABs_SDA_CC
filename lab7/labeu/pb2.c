 #include <stdio.h>
#include <stdlib.h>

//Metoda 1) Folosind splay trees, (prin rotatii + splaying )
// Obs: aceasta metoda functioneaza si pentru metoda 1 insa nu rezolva strict 
// problema cu diferenta <=1

typedef struct TreeNode {
    int elem;
    struct TreeNode *lt, *rt;
} TreeNode, *TTree;

// Creare nod nou
TreeNode* buildNod(int elem) {
    TreeNode* t = malloc(sizeof(TreeNode));
    t->elem = elem;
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

// Operația de *splaying*
TreeNode* splay(TreeNode* root, int key) {
    if (!root || root->elem == key) return root;

    if (key < root->elem) {
        if (!root->lt) return root;
        if (key < root->lt->elem) {
            root->lt->lt = splay(root->lt->lt, key);
            root = rotateRight(root);
        } else if (key > root->lt->elem) {
            root->lt->rt = splay(root->lt->rt, key);
            if (root->lt->rt) root->lt = rotateLeft(root->lt);
        }
        return root->lt ? rotateRight(root) : root;
    } else {
        if (!root->rt) return root;
        if (key > root->rt->elem) {
            root->rt->rt = splay(root->rt->rt, key);
            root = rotateLeft(root);
        } else if (key < root->rt->elem) {
            root->rt->lt = splay(root->rt->lt, key);
            if (root->rt->lt) root->rt = rotateRight(root->rt);
        }
        return root->rt ? rotateLeft(root) : root;
    }
}

// Inserare cu *splaying*
TreeNode* insertNod(TreeNode* root, int key) {
    if (!root) return buildNod(key);

    root = splay(root, key);
    if (root->elem == key) return root;

    TreeNode* newNode = buildNod(key);
    if (key < root->elem) {
        newNode->rt = root;
        newNode->lt = root->lt;
        root->lt = NULL;
    } else {
        newNode->lt = root;
        newNode->rt = root->rt;
        root->rt = NULL;
    }

    return newNode;
}

// Ștergere nod cu *splaying*
TreeNode* deleteNod(TreeNode* root, int key) {
    if (!root) return NULL;

    root = splay(root, key);

    if (root->elem != key) return root; // Nodul nu există

    // Dacă nodul are un singur subarbore, îl returnăm
    if (!root->lt) {
        TreeNode* temp = root->rt;
        free(root);
        return temp;
    } else if (!root->rt) {
        TreeNode* temp = root->lt;
        free(root);
        return temp;
    }

    // Mutăm cel mai mare nod din subarborele stâng la rădăcină
    TreeNode* newRoot = splay(root->lt, key);
    newRoot->rt = root->rt;
    free(root);

    return newRoot;
}

// Traversare inordine
void inOrder(TreeNode* root) {
    if (root) {
        inOrder(root->lt);
        printf("%d ", root->elem);
        inOrder(root->rt);
    }
}

// Testare arbore Splay complet
int main() {
    TTree root = NULL;
    int values[] = {10, 20, 30, 40, 50, 25};
	/*
		   30
		  /  \
		20    40
	   /  \     \
	 10   25    50  */
	 
    for (int i = 0; i < 6; i++)
        root = insertNod(root, values[i]);

    root = cautaNod(root, 20); // Mutăm 20 la rădăcină
    printf("Arbore după splaying pe 20: ");
    inOrder(root);
    printf("\n");

    root = deleteNod(root, 20); // Ștergem 20 și reechilibrăm arborele
    printf("Arbore după ștergerea lui 20: ");
    inOrder(root);
    printf("\n");

    return 0;
}
