#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct hashtable {
    struct nod **Table;  // vector de nod*, initial toate sunt NULL
    int nr_buckets;
    int (*hfunc)(char *);
    int size;  // cate elemente avem in hashtable
} hashtable;

typedef struct nod {
    char *val;
    struct nod *next;
} nod;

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
    h->Table = malloc(sizeof(nod *) * h->size);
    int i;
    for(i = 0; i < h->size ; i++)
        h->Table[i] = NULL;
    return h;
}

void insert( hashtable *h, char *s){
    int index = h->hfunc(s) % h->size;
    nod *n = malloc(sizeof(nod));
    h->nr_buckets++;
    n->val = strdup(s);
    n->next = h->Table[index];
    h->Table[index] = n;
}

int find(hashtable *h, char *s){
    int index = h->hfunc(s) % h->size;
    nod *p = h->Table[index];

    while(p ) {
        if(!strcmp(p->val, s))
            return 1;
        p = p -> next;
    }
    return 0;
}

void remove_element(hashtable *h, char *s) {
    int index = h->hfunc(s) % h->size;
    nod *p = h->Table[index], *prev = NULL;
    while(p){
        if(!strcmp(p->val, s)){
            if(prev)
                prev->next = p->next;
            else 
                h->Table[index] = p->next;

        free(p->val);
        free(p);
        return;
        }
        prev = p;
        p = p -> next;
    }
}

void free_hash_table(hashtable *h) {
    int i;
    for(i = 0; i< h->size; i++) {
        nod *p = h->Table[i];
        while(p) {
            nod *aux = p;
            p = p->next;
            free(aux->val);
            free(aux);
        }
    }
    free(h->Table);
    free(h);
}

int main(){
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