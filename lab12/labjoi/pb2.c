#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// -------------------------
// Definirea tipurilor
// -------------------------

// Structura pentru Book
typedef struct Book {
    char *title;
    char *author;
    int year;
} Book;

// Structura pentru Student
typedef struct Student {
    char nume[50];
    int nr;
    float medie;
} Student;

// Nod generic, care stochează un pointer la orice obiect
typedef struct Node {
    void *obj;
    struct Node *next;
} Node;

// Hashmap generic, ce conține un vector de bucket-uri
typedef struct HashTable {
    int dim;  // numărul de bucket-uri
    int (*hash_function)(void*, int);  // funcția de hash generică
    Node **buckets;
} HashTable;

// -------------------------
// Funcții de hash specifice pentru fiecare tip
// -------------------------

// Pentru studenți: folosește numele, numărul și media – o formulă simplificată
int hash_student(void *obj, int dim) {
    Student *stud = (Student *) obj;
    int sum = 0;
    for (int i = 0; i < strlen(stud->nume); i++) {
         sum += (i + 1) * stud->nume[i];
    }
    sum += stud->nr * 7;
    sum += (int)(stud->medie * 10);
    return sum % dim;
}

// Pentru cărți: folosește titlul
int hash_book(void *obj, int dim) {
    Book *b = (Book *) obj;
    int sum = 0;
    for (int i = 0; i < strlen(b->title); i++) {
         sum += (i + 1) * b->title[i];
    }
    return sum % dim;
}

// -------------------------
// Inițializarea, inserarea și eliberarea hashmap-ului
// -------------------------

// Inițializează un hashmap generic cu n bucket-uri folosind funcția de hash primită.
HashTable *initialize_hash_table(int n, int (*func)(void*, int)) {
    HashTable *map = malloc(sizeof(HashTable));
    map->dim = n;
    map->hash_function = func;
    map->buckets = malloc(n * sizeof(Node *));
    for (int i = 0; i < n; i++) {
         map->buckets[i] = NULL;
    }
    return map;
}

// Inserează un obiect generic în hashmap.
void insert(HashTable *map, void *obj) {
    int index = map->hash_function(obj, map->dim);
    Node *newNode = malloc(sizeof(Node));
    newNode->obj = obj;
    newNode->next = map->buckets[index];
    map->buckets[index] = newNode;
}

// Eliberează memoria alocată pentru hashmap (doar nodurile; gestionarea obiectelor se face separat).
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

// -------------------------
// Funcția generică count_if
// -------------------------
// Parcurge toate elementele din hashmap și returnează numărul de elemente pentru care 
// funcția de test "test" returnează nenul (1). Parametrul "param" este transmis funcției de test.
int count_if(HashTable *map, int (*test)(void*, void*), void *param) {
    int count = 0;
    for (int i = 0; i < map->dim; i++) {
        Node *p = map->buckets[i];
        while (p) {
            if (test(p->obj, param))
                count++;
            p = p->next;
        }
    }
    return count;
}

// -------------------------
// Funcții de test pentru filtrare
// -------------------------

// Test pentru studenți: returnează 1 dacă media este între 7 și 9, altfel 0.
int test_student_media(void *obj, void *param) {
    (void)param; // nu este folosit
    Student *s = (Student*) obj;
    return (s->medie >= 7.0 && s->medie <= 9.0) ? 1 : 0;
}

// Test pentru cărți: returnează 1 dacă autorul cărții este egal cu autorul transmis prin parametru.
int test_book_by_author(void *obj, void *param) {
    Book *b = (Book*) obj;
    char *target_author = (char*) param;
    return (strcmp(b->author, target_author) == 0) ? 1 : 0;
}

// -------------------------
// Funcția main - testare
// -------------------------
int main() {
    // Creare hashmap pentru studenți (folosim hash_student)
    HashTable *studentMap = initialize_hash_table(10, hash_student);
    
    Student *s1 = malloc(sizeof(Student));
    strcpy(s1->nume, "Alice");
    s1->nr = 1001;
    s1->medie = 8.5;
    
    Student *s2 = malloc(sizeof(Student));
    strcpy(s2->nume, "Bob");
    s2->nr = 1002;
    s2->medie = 7.2;
    
    Student *s3 = malloc(sizeof(Student));
    strcpy(s3->nume, "Charlie");
    s3->nr = 1003;
    s3->medie = 6.9;
    
    insert(studentMap, s1);
    insert(studentMap, s2);
    insert(studentMap, s3);
    
    // Numărăm studenții cu media între 7 și 9
    int count_students = count_if(studentMap, test_student_media, NULL);
    printf("Numarul de studenti cu media intre 7 si 9 este: %d\n", count_students);
    
    // Creare hashmap pentru cărți (folosim hash_book)
    HashTable *bookMap = initialize_hash_table(10, hash_book);
    
    Book *b1 = malloc(sizeof(Book));
    b1->title = strdup("Book One");
    b1->author = strdup("Author A");
    b1->year = 2005;
    
    Book *b2 = malloc(sizeof(Book));
    b2->title = strdup("Book Two");
    b2->author = strdup("Author B");
    b2->year = 1999;
    
    Book *b3 = malloc(sizeof(Book));
    b3->title = strdup("Book Three");
    b3->author = strdup("Author A");
    b3->year = 2010;
    
    insert(bookMap, b1);
    insert(bookMap, b2);
    insert(bookMap, b3);
    
    char target_author[] = "Author A";
    // Numărăm cărțile scrise de "Author A"
    int count_books = count_if(bookMap, test_book_by_author, target_author);
    printf("Numarul de carti scrise de '%s' este: %d\n", target_author, count_books);
    
    // Eliberăm memoria hashmap-urilor (nodurile sunt eliberate, obiectele se eliberează separat)
    free_hash_table(studentMap);
    free_hash_table(bookMap);
    
    // Eliberăm objetoale Student
    free(s1); free(s2); free(s3);
    
    // Eliberăm objetoalele Book
    free(b1->title); free(b1->author); free(b1);
    free(b2->title); free(b2->author); free(b2);
    free(b3->title); free(b3->author); free(b3);
    
    return 0;
}
