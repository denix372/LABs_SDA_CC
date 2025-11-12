#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    void *data;
    struct node *next;
    struct node *prev;
} node;

typedef struct TDoubleLinkedList {
    node *head;
    node *tail;
    int len;
} TDoubleLinkedList;

TDoubleLinkedList* init() {
    TDoubleLinkedList *list = malloc(sizeof(TDoubleLinkedList));
    list->head = NULL;
    list->tail = NULL;
    list->len = 0;
    return list;
}

void add(TDoubleLinkedList *list, void *data, size_t data_size) {
    node *new_node = malloc(sizeof(node));
    new_node->data = malloc(data_size);
    memcpy(new_node->data, data, data_size);

    new_node->next = NULL;
    new_node->prev = list->tail;

    if (list->tail) {
        list->tail->next = new_node;
    } else {
        list->head = new_node;
    }
    list->tail = new_node;
    list->len++;
}

void add_at_position(TDoubleLinkedList *list, void *data, size_t data_size, int pos) {
    if (pos < 0 || pos > list->len) {
        printf("Pozitie invalida\n");
        return;
    }

    node *new_node = malloc(sizeof(node));
    new_node->data = malloc(data_size);
    memcpy(new_node->data, data, data_size);

    if (pos == 0) {
        new_node->next = list->head;
        new_node->prev = NULL;
        if (list->head) list->head->prev = new_node;
        list->head = new_node;
        if (list->len == 0) list->tail = new_node;
    } else if (pos == list->len) {
        new_node->next = NULL;
        new_node->prev = list->tail;
        if (list->tail) list->tail->next = new_node;
        list->tail = new_node;
    } else {
        node *temp;
        if (pos <= list->len / 2) {
            temp = list->head;
            for (int i = 0; i < pos; i++) temp = temp->next;
        } else {
            temp = list->tail;
            for (int i = list->len - 1; i > pos; i--) temp = temp->prev;
        }

        new_node->next = temp;
        new_node->prev = temp->prev;
        temp->prev->next = new_node;
        temp->prev = new_node;
    }
    list->len++;
}

void remove_node(TDoubleLinkedList *list, int pos) {
    if (pos < 0 || pos >= list->len) {
        printf("Pozitie invalida\n");
        return;
    }

    node *temp;
    if (pos == 0) {
        temp = list->head;
        list->head = list->head->next;
        if (list->head) list->head->prev = NULL;
        else list->tail = NULL;
    } else if (pos == list->len - 1) {
        temp = list->tail;
        list->tail = list->tail->prev;
        if (list->tail) list->tail->next = NULL;
        else list->head = NULL;
    } else {
        temp = list->head;
        for (int i = 0; i < pos; i++) temp = temp->next;
        temp->prev->next = temp->next;
        temp->next->prev = temp->prev;
    }

    free(temp->data);
    free(temp);
    list->len--;
}

void print(TDoubleLinkedList *list, void (*print_func)(void *)) {
    node *temp = list->head;
    while (temp) {
        print_func(temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void print_reversed(TDoubleLinkedList *list, void (*print_func)(void *)) {
    node *temp = list->tail;
    while (temp) {
        print_func(temp->data);
        temp = temp->prev;
    }
    printf("NULL\n");
}

void free_list(TDoubleLinkedList *list) {
    node *temp = list->head;
    while (temp) {
        node *next = temp->next;
        free(temp->data);
        free(temp);
        temp = next;
    }
    free(list);
}

void print_int(void *data) {
    printf("%d -> ", *(int *)data);
}

void print_string(void *data) {
    printf("%s -> ", (char *)data);
}

void add_in_order(TDoubleLinkedList *list, void *data) {
    node *new_node = malloc(sizeof(node));
    new_node->data = malloc(sizeof(int));
    memcpy(new_node->data, data, sizeof(int));

    if (list->head == NULL) { 
        // Lista este goală
        new_node->next = NULL;
        new_node->prev = NULL;
        list->head = new_node;
        list->tail = new_node;
    } else if (*(int *)data <= *(int *)list->head->data) {
        // Inserează la începutul listei
        new_node->next = list->head;
        new_node->prev = NULL;
        list->head->prev = new_node;
        list->head = new_node;
    } else if (*(int *)data >= *(int *)list->tail->data) {
        // Inserează la sfârșitul listei
        new_node->next = NULL;
        new_node->prev = list->tail;
        list->tail->next = new_node;
        list->tail = new_node;
    } else {
        // Inserează între noduri (în ordine crescătoare)
        node *current = list->head;
        while (current != NULL && *(int *)data > *(int *)current->data) {
            current = current->next;
        }

        new_node->next = current;
        new_node->prev = current->prev;
        current->prev->next = new_node;
        current->prev = new_node;
    }

    list->len++; // Actualizează lungimea listei
}

int main() {
    TDoubleLinkedList *list = init();

    // Test pentru numere întregi
    int a = 1, b = 2, c = 3;
    add(list, &a, sizeof(int));
    add(list, &b, sizeof(int));
    add(list, &c, sizeof(int));
    printf("Lista înainte de adăugare la poziție:\n");
    print(list, print_int);

    int d = 0;
    add_at_position(list, &d, sizeof(int), 1);
    printf("Lista după adăugare la poziție:\n");
    print(list, print_int);

    remove_node(list, 2);
    printf("Lista după ștergere:\n");
    print(list, print_int);

    print_reversed(list, print_int);

    free_list(list);

    // Test pentru stringuri
    TDoubleLinkedList *string_list = init();
    char s1[] = "Hello", s2[] = "World", s3[] = "!";
    add(string_list, s1, sizeof(s1));
    add(string_list, s2, sizeof(s2));
    add(string_list, s3, sizeof(s3));

    printf("Lista de stringuri:\n");
    print(string_list, print_string);

    free_list(string_list);

    return 0;
}
