#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Book {
    char *title;
    char *author;
    int year;
} Book;

typedef struct Student {
    char nume[50];
    int nr;
    float medie;
} Student;

typedef struct Node {
    void *obj;
    struct Node *next;
} Node;

typedef struct HashTable {
    int dim; 
    int (*hash_function)(void*, int); 
    Node **buckets;
} HashTable;

//---------------------------------------------------
// Funcții de hash specifice pentru fiecare tip:
// Pentru studenți folosim numărul matricol (și, opțional, numele și media)
int hash_student(void *obj, int dim) {
    Student *stud = (Student*) obj;
    int sum = 0;
    // Exemplu de funcție de hash pentru Student
    for (int i = 0; i < strlen(stud->nume); i++) {
        sum += (i+1) * stud->nume[i];
    }
    sum += stud->nr * 7 + (int)(stud->medie * 10);
    return sum % dim;
}

// Pentru cărți folosim titlul cărții
int hash_book(void *obj, int dim) {
    Book *book = (Book*) obj;
    int sum = 0;
    for (int i = 0; i < strlen(book->title); i++) {
        sum += (i+1) * book->title[i];
    }
    return sum % dim;
}

//---------------------------------------------------
// Funcții de comparație:
// Pentru Student, comparăm numărul matricol
int compare_student(void *a, void *b) {
    Student *s1 = (Student*) a;
    Student *s2 = (Student*) b;
    return s1->nr - s2->nr;
}

// Pentru Book, comparăm titlurile
int compare_book(void *a, void *b) {
    Book *b1 = (Book*) a;
    Book *b2 = (Book*) b;
    return strcmp(b1->title, b2->title);
}

//---------------------------------------------------
// Inițializarea unui HashTable generic
HashTable *initialize_hash_table(int n, int (*func)(void*, int)) {
    HashTable *map = (HashTable*) malloc(sizeof(HashTable));
    map->dim = n;
    map->hash_function = func;
    map->buckets = (Node**) malloc(n * sizeof(Node*));
    for (int i = 0; i < n; i++){
        map->buckets[i] = NULL;
    }
    return map;
}

// Inserare generică
void insert(HashTable *map, void *obj) {
    int index = map->hash_function(obj, map->dim);
    Node *newNode = (Node*) malloc(sizeof(Node));
    newNode->obj = obj;
    newNode->next = map->buckets[index];
    map->buckets[index] = newNode;
}

// Căutare generică – returnează pointerul la obiectul găsit sau NULL
void *search(HashTable *map, void *key, int (*compare)(void*, void*)) {
    int index = map->hash_function(key, map->dim);
    Node *p = map->buckets[index];
    while (p) {
        if (compare(p->obj, key) == 0)
            return p->obj;
        p = p->next;
    }
    return NULL;
}

// Ștergere generică – se eliberează nodul; atenție: eliberăm doar nodul, nu și obiectul (gestionați obiectul separat, dacă este necesar)
void delete_element(HashTable *map, void *key, int (*compare)(void*, void*)) {
    int index = map->hash_function(key, map->dim);
    Node *p = map->buckets[index], *prev = NULL;
    while (p) {
        if (compare(p->obj, key) == 0) {
            if (prev)
                prev->next = p->next;
            else
                map->buckets[index] = p->next;
            free(p);
            return;
        }
        prev = p;
        p = p->next;
    }
}

// Eliberarea memoriei pentru hash table și noduri
void free_hash_table(HashTable *map) {
    for (int i = 0; i < map->dim; i++) {
        Node *p = map->buckets[i];
        while (p) {
            Node *temp = p;
            p = p->next;
            free(temp);
        }
    }
    free(map->buckets);
    free(map);
}

//---------------------------------------------------
// Funcția main: testăm cu un hash table pentru studenți și unul pentru cărți.
int main() {
    // Hash table pentru studenți: folosim funcția hash_student
    HashTable *student_map = initialize_hash_table(10, hash_student);
    
    Student *s1 = malloc(sizeof(Student));
    strcpy(s1->nume, "Denis Popescu");
    s1->nr = 1234;
    s1->medie = 8.5;
    
    Student *s2 = malloc(sizeof(Student));
    strcpy(s2->nume, "Maria Ionescu");
    s2->nr = 5678;
    s2->medie = 9.2;
    
    insert(student_map, s1);
    insert(student_map, s2);
    
    // Căutăm studentul s1
    Student *found_student = search(student_map, s1, compare_student);
    if(found_student)
        printf("Student găsit: %s, Nr: %d, Media: %.2f\n",
               found_student->nume, found_student->nr, found_student->medie);
    else
        printf("Studentul nu a fost găsit.\n");
        
    // Ștergem studentul s1
    delete_element(student_map, s1, compare_student);
    found_student = search(student_map, s1, compare_student);
    if(!found_student)
        printf("Studentul a fost șters cu succes.\n");
        
    // Hash table pentru cărți: folosim funcția hash_book
    HashTable *book_map = initialize_hash_table(10, hash_book);
    
    Book *b1 = malloc(sizeof(Book));
    b1->title = strdup("The Great Gatsby");
    b1->author = strdup("F. Scott Fitzgerald");
    b1->year = 1925;
    
    Book *b2 = malloc(sizeof(Book));
    b2->title = strdup("1984");
    b2->author = strdup("George Orwell");
    b2->year = 1949;
    
    insert(book_map, b1);
    insert(book_map, b2);
    
    // Căutăm cartea b1
    Book *found_book = search(book_map, b1, compare_book);
    if(found_book)
        printf("Carte găsită: %s de %s (%d)\n",
               found_book->title, found_book->author, found_book->year);
    else
        printf("Cartea nu a fost găsită.\n");
    
    // Ștergem cartea b2
    delete_element(book_map, b2, compare_book);
    found_book = search(book_map, b2, compare_book);
    if(!found_book)
        printf("Cartea a fost ștearsă cu succes.\n");
    
    // Eliberăm memoria hash table-urilor
    free_hash_table(student_map);
    free_hash_table(book_map);
    
    // Eliberăm obiectele
    free(s1);
    free(s2);
    
    free(b1->title);
    free(b1->author);
    free(b1);
    
    free(b2->title);
    free(b2->author);
    free(b2);
    
    return 0;
}
