#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Student {
    char nume[50];
    int nr;
    float medie;
}Student;

typedef struct Node{
    Student stud;
    struct Node *next;
}Node;

typedef struct HashTable {
    int dim;
    int (*hash_function)(Student*, int);
    Node **buckets;
}HashTable;

//1.
int hash_function(Student *stud, int dim) {
    int i, sum = 0;
    for(i= 0; i< strlen(stud->nume); i++)
        sum += (i+ 1) * stud->nume[i] * stud->nr * (int)stud->medie;
    return sum % dim;
}

//2.
HashTable * initialize_hash_table(int n, int (*func)(Student* , int )) {
    HashTable *map = (HashTable *)malloc(sizeof(HashTable));
    map->dim = n;
    map->hash_function = func;
    map->buckets = malloc(sizeof(Node *) * n);
    
    int i;
    for(i = 0; i < map->dim; i++)
        map->buckets[i] = NULL;
    return map;
}

//3.
void insert(HashTable *map, Student stud){
    int index = map->hash_function(&stud, map->dim);
    Node *new = malloc(sizeof(Node));
    new -> stud = stud;
    new->next = map->buckets[index];
    map->buckets[index] = new;
}

//4.
Student *search(HashTable *map, Student stud) {
    int index = map->hash_function(&stud, map->dim);
    Node *p = map->buckets[index];

    while (p && p->stud.nr != stud.nr) {
        p = p->next;
    }
    // returnam null in caz contrar
    return &p->stud;
}

//5
void delete(HashTable *map, Student stud){
    int index = map->hash_function( &stud, map->dim);
    Node *p = map->buckets[index], *prev = NULL;

    while(p){
        if(p->stud.nr == stud.nr) {
            if(prev)
                prev->next = p->next;
            else 
                map->buckets[index] = p->next;
            free(p);
            return;
        }
        prev = p;
        p = p -> next;
    }
}

int main() {
    HashTable *map =  initialize_hash_table(10, hash_function);

    Student s1 = {"Denis Popescu", 1234, 8.5};
    Student s2 = {"Maria Ionescu", 5678, 9.2};
    Student s3 = {"Andrei Vasilescu", 9012, 7.8};

    // Inserăm studenți
    insert(map, s1);
    insert(map, s2);
    insert(map, s3);

    // Căutăm un student
    Student *found = search(map, s2);
    if (found)
        printf("Student găsit: %s, Nr Matricol: %d, Nota: %.2f\n", found->nume, found->nr, found->medie);
    else
        printf("Studentul nu a fost găsit.\n");

    // Ștergem un student
    delete(map, s2);
    if (!search(map, s2))
        printf("Studentul a fost șters cu succes.\n");

    return 0;
}
