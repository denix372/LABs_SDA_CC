#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    void *data;
    struct node *next;
    struct node *prev;
} node;

typedef struct TDoubleLinkedList {
    node *sentinel;
    int len;
} TDoubleLinkedList;

TDoubleLinkedList* init() {
    TDoubleLinkedList *list = malloc(sizeof(TDoubleLinkedList));
    node *sentinel = malloc(sizeof(node));
    sentinel->next = sentinel;
    sentinel->prev = sentinel;
    sentinel->data = NULL; // Opțional: nu conține date utile
    list->sentinel = sentinel;
    list->len = 0;
    return list;
}

void add(TDoubleLinkedList *list, void *data, size_t data_size) {
    node *new_node = malloc(sizeof(node));
    new_node->data = malloc(data_size);
    memcpy(new_node->data, data, data_size);

    new_node->next = list->sentinel;
    new_node->prev = list->sentinel->prev;

    list->sentinel->prev->next = new_node;
    list->sentinel->prev = new_node;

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
        new_node->next = list->sentinel->next;
        new_node->prev = list->sentinel;

        list->sentinel->next->prev = new_node;
        list->sentinel->next = new_node;
    } else if (pos == list->len) {
        add(list, data, data_size); // Echivalent cu adăugarea la sfârșit
    } else {
        node *temp;
        if (pos <= list->len / 2) {
            temp = list->sentinel->next;
            for (int i = 0; i < pos; i++) temp = temp->next;
        } else {
            temp = list->sentinel->prev;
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
        temp = list->sentinel->next;
        list->sentinel->next = temp->next;
        temp->next->prev = list->sentinel;
    } else if (pos == list->len - 1) {
        temp = list->sentinel->prev;
        list->sentinel->prev = temp->prev;
        temp->prev->next = list->sentinel;
    } else {
        temp = list->sentinel->next;
        for (int i = 0; i < pos; i++) temp = temp->next;

        temp->prev->next = temp->next;
        temp->next->prev = temp->prev;
    }

    free(temp->data);
    free(temp);
    list->len--;
}

void print(TDoubleLinkedList *list, void (*print_func)(void *)) {
    node *temp = list->sentinel->next;
    while (temp != list->sentinel) {
        print_func(temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void print_reversed(TDoubleLinkedList *list, void (*print_func)(void *)) {
    node *temp = list->sentinel->prev;
    while (temp != list->sentinel) {
        print_func(temp->data);
        temp = temp->prev;
    }
    printf("NULL\n");
}

void free_list(TDoubleLinkedList *list) {
    node *temp = list->sentinel->next;
    while (temp != list->sentinel) {
        node *next = temp->next;
        free(temp->data);
        free(temp);
        temp = next;
    }
    free(list->sentinel);
    free(list);
}

void print_int(void *data) {
    printf("%d -> ", *(int *)data);
}

int main() {
    TDoubleLinkedList *list = init();

    int a = 1, b = 2, c = 3;
    add(list, &a, sizeof(int));
    add(list, &b, sizeof(int));
    add(list, &c, sizeof(int));

    printf("Lista:\n");
    print(list, print_int);

    remove_node(list, 1);
    printf("Lista după ștergerea elementului de la poziția 1:\n");
    print(list, print_int);

    print_reversed(list, print_int);

    free_list(list);
    return 0;
}
