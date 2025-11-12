#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define H 13  // Dimensiunea tabelului hash

// Structură pentru utilizatori (lista înlănțuită)
typedef struct nod {
    char *username;
    char *password;
    struct nod *next;
} Nod;

typedef Nod *HashTable[H];  // Tabel hash cu liste înlănțuite

// Funcție de dispersie (hash)
int hash(char *s) {
    int sum = 0;
    for (int i = 0; i < strlen(s); i++)
        sum += s[i];
    return sum % H;  // Distribuie utilizatorii în 13 poziții
}

// Inițializare tabel hash
void initTable(HashTable t) {
    for (int i = 0; i < H; i++)
        t[i] = NULL;
}

// Inserare utilizator cu parolă
void putUser(HashTable t, char *username, char *password) {
    int k = hash(username);
    Nod *pn = (Nod *)malloc(sizeof(Nod));
    pn->username = strdup(username);
    pn->password = strdup(password);
    pn->next = t[k];
    t[k] = pn;
}

// Căutare utilizator
Nod *findUser(HashTable t, char *username) {
    int k = hash(username);
    Nod *p = t[k];
    while (p != NULL && strcmp(p->username, username) != 0)
        p = p->next;
    return p;  // Returnează utilizatorul sau NULL dacă nu există
}

// Autentificare utilizator
void login(HashTable t, char *username, char *password) {
    Nod *user = findUser(t, username);
    if (user == NULL) {
        printf("Eroare: Utilizatorul nu există!\n");
    } else if (strcmp(user->password, password) == 0) {
        printf("Autentificare reușită! Bun venit, %s!\n", username);
    } else {
        printf("Eroare: Parolă incorectă!\n");
    }
}

// Eliberare memorie
void freeTable(HashTable t) {
    for (int i = 0; i < H; i++) {
        Nod *p = t[i];
        while (p != NULL) {
            Nod *temp = p;
            p = p->next;
            free(temp->username);
            free(temp->password);
            free(temp);
        }
    }
}

// Main – Citire date și autentificare
int main() {
    HashTable users;
    char username[50], password[50];

    initTable(users);

    // Adăugare utilizatori
    putUser(users, "denis", "parola123");
    putUser(users, "alex", "qwerty");
    putUser(users, "maria", "abc123");

    // Cerere autentificare
    printf("Introduceți username: ");
    scanf("%s", username);
    printf("Introduceți parola: ");
    scanf("%s", password);

    login(users, username, password);

    // Eliberare memorie
    freeTable(users);

    return 0;
}
