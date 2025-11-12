#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// -------------------------
// Definirea tipurilor de date
// -------------------------

// Structură pentru Book
typedef struct Book {
    char *title;
    char *author;
    int year;
} Book;

// Structură pentru Student
typedef struct Student {
    char nume[50];
    int nr;
    float medie;
} Student;

// Nod generic, ce poate stoca un obiect (Book, Student etc.)
typedef struct Node {
    void *obj;
    struct Node *next;
} Node;

// Hashmap generic, folosit cu noduri de tip generic
typedef struct HashTable {
    int dim; // numărul de bucket-uri
    int (*hash_function)(void*, int); // funcție de hash generică
    Node **buckets;
} HashTable;

// -------------------------
// Funcții de hash specifice
// -------------------------

// Funcție de hash pentru Book – se folosește titlul
int hash_book(void *obj, int dim) {
    Book *b = (Book *)obj;
    int sum = 0;
    for (int i = 0; i < strlen(b->title); i++) {
        sum += (i + 1) * b->title[i];
    }
    return sum % dim;
}

// Funcție de hash pentru Student – se folosește numele, numărul și media
int hash_student(void *obj, int dim) {
    Student *s = (Student *)obj;
    int sum = 0;
    for (int i = 0; i < strlen(s->nume); i++) {
        sum += (i + 1) * s->nume[i];
    }
    sum += s->nr * 7 + (int)(s->medie * 10);
    return sum % dim;
}

// -------------------------
// Funcții de comparație specifice
// -------------------------

// Comparație pentru Student – se compară numărul matricol
int compare_student(void *a, void *b) {
    Student *s1 = (Student*) a;
    Student *s2 = (Student*) b;
    return s1->nr - s2->nr;
}

// Comparație pentru Book – se compară titlurile
int compare_book(void *a, void *b) {
    Book *b1 = (Book*) a;
    Book *b2 = (Book*) b;
    return strcmp(b1->title, b2->title);
}

// -------------------------
// Inițializarea, inserarea, ștergerea, căutarea și eliberarea hashmap-ului
// -------------------------

// Inițializează un hashmap generic cu n bucket-uri și funcția de hash primită
HashTable *initialize_hash_table(int n, int (*hash_func)(void*, int)) {
    HashTable *map = (HashTable*) malloc(sizeof(HashTable));
    map->dim = n;
    map->hash_function = hash_func;
    map->buckets = (Node**) malloc(n * sizeof(Node*));
    for (int i = 0; i < n; i++){
       map->buckets[i] = NULL;
    }
    return map;
}

// Inserare generică în hashmap
void insert(HashTable *map, void *obj) {
    int index = map->hash_function(obj, map->dim);
    Node *newNode = (Node*) malloc(sizeof(Node));
    newNode->obj = obj;
    newNode->next = map->buckets[index];
    map->buckets[index] = newNode;
}

// Căutare generică în hashmap – returnează pointerul la obiectul găsit sau NULL, folosind funcția de comparație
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

// Ștergere generică din hashmap – eliberează nodul (nu și obiectul, pentru a evita dublu free)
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

// Eliberare memorie pentru hashmap (eliberează nodurile, dar nu și obiectele inserate)
void free_hash_table(HashTable *map) {
    for (int i = 0; i < map->dim; i++){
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

// Funcții auxiliare pentru afișare – doar pentru vizualizare
void print_book_hash(HashTable *map) {
    for (int i = 0; i < map->dim; i++){
        Node *p = map->buckets[i];
        while (p) {
            Book *b = (Book*) p->obj;
            printf("Title: %s, Author: %s, Year: %d\n", b->title, b->author, b->year);
            p = p->next;
        }
    }
}

void print_student_hash(HashTable *map) {
    for (int i = 0; i < map->dim; i++){
        Node *p = map->buckets[i];
        while (p) {
            Student *s = (Student*) p->obj;
            printf("Name: %s, Nr: %d, Media: %.2f\n", s->nume, s->nr, s->medie);
            p = p->next;
        }
    }
}

// -------------------------
// Funcția generică de filtrare a unui hashmap
// -------------------------
// filter_hashmap primește un hashmap original și o funcție de filtrare care, pentru fiecare obiect, 
// returnează 1 (dacă obiectul respectă condiția) sau 0. Funcția construiește un nou hashmap cu acelea 
// obiecte care respectă condiția.
HashTable *filter_hashmap(HashTable *orig, int (*filter)(void*)) {
    HashTable *filtered = initialize_hash_table(orig->dim, orig->hash_function);
    for (int i = 0; i < orig->dim; i++){
         Node *p = orig->buckets[i];
         while (p != NULL) {
             if (filter(p->obj)) {
                 insert(filtered, p->obj);
             }
             p = p->next;
         }
    }
    return filtered;
}

// Funcție de filtrare pentru Book: păstrează doar cărțile publicate după anul 2000
int filter_book_after2000(void *obj) {
    Book *b = (Book *)obj;
    return (b->year > 2000);
}

// Funcție de filtrare pentru Student: păstrează doar studenții cu media mai mare decât 8
int filter_student_above8(void *obj) {
    Student *s = (Student *)obj;
    return (s->medie > 8.0);
}

// -------------------------
// Funcția main pentru testare
// -------------------------
int main() {
    // --------------------
    // Testare pentru Book
    // --------------------
    HashTable *bookMap = initialize_hash_table(10, hash_book);

    Book *b1 = malloc(sizeof(Book));
    b1->title = strdup("The Great Gatsby");
    b1->author = strdup("F. Scott Fitzgerald");
    b1->year = 1925;

    Book *b2 = malloc(sizeof(Book));
    b2->title = strdup("Harry Potter and the Goblet of Fire");
    b2->author = strdup("J.K. Rowling");
    b2->year = 2000;  // nu este > 2000

    Book *b3 = malloc(sizeof(Book));
    b3->title = strdup("The Road");
    b3->author = strdup("Cormac McCarthy");
    b3->year = 2006;

    // Inserăm cărți
    insert(bookMap, b1);
    insert(bookMap, b2);
    insert(bookMap, b3);

    printf("Toate cărțile:\n");
    print_book_hash(bookMap);

    // Filtrare pentru cărți publicate după anul 2000
    HashTable *filteredBooks = filter_hashmap(bookMap, filter_book_after2000);
    printf("\nCărți publicate după anul 2000:\n");
    print_book_hash(filteredBooks);

    // --------------------
    // Testare pentru Student
    // --------------------
    HashTable *studentMap = initialize_hash_table(10, hash_student);

    Student *s1_obj = malloc(sizeof(Student));
    strcpy(s1_obj->nume, "Alice");
    s1_obj->nr = 1001;
    s1_obj->medie = 8.0;

    Student *s2_obj = malloc(sizeof(Student));
    strcpy(s2_obj->nume, "Bob");
    s2_obj->nr = 1002;
    s2_obj->medie = 8.9;

    Student *s3_obj = malloc(sizeof(Student));
    strcpy(s3_obj->nume, "Charlie");
    s3_obj->nr = 1003;
    s3_obj->medie = 7.5;

    // Inserăm studenți
    insert(studentMap, s1_obj);
    insert(studentMap, s2_obj);
    insert(studentMap, s3_obj);

    printf("\nToți studenții:\n");
    print_student_hash(studentMap);

    // Filtrare pentru studenți cu media > 8
    HashTable *filteredStudents = filter_hashmap(studentMap, filter_student_above8);
    printf("\nStudenți cu media mai mare decât 8:\n");
    print_student_hash(filteredStudents);

    // --------------------
    // Eliberare memorie
    // --------------------
    // Eliberăm nodurile și structurile de tip hashmap (nu eliberăm obiectele de tip Book/Student, pentru a evita dubla eliberare)
    free_hash_table(bookMap);
    free_hash_table(filteredBooks);
    free_hash_table(studentMap);
    free_hash_table(filteredStudents);

    // Eliberăm obiectele Book
    free(b1->title); free(b1->author); free(b1);
    free(b2->title); free(b2->author); free(b2);
    free(b3->title); free(b3->author); free(b3);

    // Eliberăm obiectele Student
    free(s1_obj);
    free(s2_obj);
    free(s3_obj);

    return 0;
}
