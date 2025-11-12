#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structura pentru Student
typedef struct Student {
    char nume[50];
    int nr;
    float medie;
} Student;

// Nod generic pentru hashmap
typedef struct Node {
    void *obj;           // Obiectul stocat (de exemplu, un Student)
    struct Node *next;   // Legătura la următorul nod
} Node;

// Structura HashTable
typedef struct HashTable {
    int dim;                                     // Numărul de bucket-uri
    int (*hash_function)(void*, int);            // Funcția de hash generică
    Node **buckets;                              // Vectorul de bucket-uri (liste de noduri)
} HashTable;

// Funcție de hash pentru obiecte de tip Student
int hash_student(void *obj, int dim) {
    Student *stud = (Student*) obj;
    int sum = 0;
    for (int i = 0; i < strlen(stud->nume); i++) {
         sum += (i + 1) * stud->nume[i];
    }
    sum += stud->nr * 7 + (int)(stud->medie * 10);
    return sum % dim;
}

// Funcția de inițializare a unui HashTable
HashTable *initialize_hash_table(int n, int (*hash_func)(void*, int)) {
    HashTable *map = malloc(sizeof(HashTable));
    map->dim = n;
    map->hash_function = hash_func;
    map->buckets = malloc(n * sizeof(Node*));
    for (int i = 0; i < n; i++) {
         map->buckets[i] = NULL;
    }
    return map;
}

// Inseră un obiect generic în HashTable
void insert(HashTable *map, void *obj) {
    int index = map->hash_function(obj, map->dim);
    Node *newNode = malloc(sizeof(Node));
    newNode->obj = obj;
    newNode->next = map->buckets[index];
    map->buckets[index] = newNode;
}

// Funcția generică map_hashmap: aplică funcția transform asupra fiecărui obiect din hashmap
void map_hashmap(HashTable *map, void *(*transform)(void *)) {
    for (int i = 0; i < map->dim; i++) {
         Node *p = map->buckets[i];
         while (p) {
              // Actualizează obiectul folosind funcția de transformare
              p->obj = transform(p->obj);
              p = p->next;
         }
    }
}

// Funcția de transformare pentru studenți: adaugă 0.5 puncte bonus la media studentului (maxim 10)
void *bonus_student(void *obj) {
     Student *stud = (Student*) obj;
     stud->medie += 0.5;
     if (stud->medie > 10.0)
         stud->medie = 10.0;
     return stud;
}

// Funcție utilă pentru afișarea studenților din hashmap
void print_students(HashTable *map) {
     for (int i = 0; i < map->dim; i++){
         Node *p = map->buckets[i];
         while(p) {
              Student *stud = (Student*) p->obj;
              printf("Student: %s, nr: %d, medie: %.2f\n", stud->nume, stud->nr, stud->medie);
              p = p->next;
         }
     }
}

// Eliberare hashmap (doar nodurile și vectorul de bucket-uri; obiectele se eliberează separat)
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

int main() {
    // Creăm un hashmap pentru studenți (folosim hash_student)
    HashTable *studentMap = initialize_hash_table(10, hash_student);
    
    // Alocăm și inițializăm câțiva studenți
    Student *s1 = malloc(sizeof(Student));
    strcpy(s1->nume, "Alice");
    s1->nr = 1001;
    s1->medie = 8.0;
    
    Student *s2 = malloc(sizeof(Student));
    strcpy(s2->nume, "Bob");
    s2->nr = 1002;
    s2->medie = 7.5;
    
    Student *s3 = malloc(sizeof(Student));
    strcpy(s3->nume, "Charlie");
    s3->nr = 1003;
    s3->medie = 9.5;
    
    // Inserăm studenții în hashmap
    insert(studentMap, s1);
    insert(studentMap, s2);
    insert(studentMap, s3);
    
    printf("Inainte de bonus:\n");
    print_students(studentMap);
    
    // Actualizează media tuturor studenților cu 0.5 puncte bonus (maxim 10)
    map_hashmap(studentMap, bonus_student);
    
    printf("\nDupa bonus:\n");
    print_students(studentMap);
    
    // Eliberăm memoria hashmap-ului și obiectele
    free_hash_table(studentMap);
    free(s1);
    free(s2);
    free(s3);
    
    return 0;
}
