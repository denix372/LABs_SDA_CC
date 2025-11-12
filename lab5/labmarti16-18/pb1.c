#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int data;
    struct node *next;
} node;

typedef struct Stack {
    node *top;
    int len;
} Stack;

typedef struct Queue {
    node *head, *tail;
    int len;
} Queue;

void init(Stack **s) {
    *s = (Stack *)malloc(sizeof(Stack));
    (*s)->top = NULL;
    (*s)->len = 0;
}

void init_queue(Queue **q) {
    *q = (Queue *)malloc(sizeof(Queue));
    (*q)->head = NULL;
    (*q)->tail = NULL;
    (*q)->len = 0;
}

void free_stack(Stack **s) {
    node *current = (*s)->top;
    while (current) {
        node *next_node = current->next;
        free(current);
        current = next_node;
    }
    free(*s);
    *s = NULL;
}

void free_queue(Queue **q) {
    node *current = (*q)->head;
    while (current) {
        node *next_node = current->next;
        free(current);
        current = next_node;
    }
    free(*q);
    *q = NULL;
}

int add_stack(Stack *s, int val) {
    node *new_node = (node *)malloc(sizeof(node));
    if (!new_node) return 0;
    new_node->data = val;
    new_node->next = s->top;
    s->top = new_node;
    s->len++;
    return 1;
}

int add_queue(Queue *q, int val) {
    node *new_node = (node *)malloc(sizeof(node));
    if (!new_node) return 0;
    new_node->data = val;
    new_node->next = NULL;
    if (!q->tail) {
        q->head = q->tail = new_node;
    } else {
        q->tail->next = new_node;
        q->tail = new_node;
    }
    q->len++;
    return 1;
}

int pop_stack(Stack *s) {
    if (!s->top) return -1;
    node *top_node = s->top;
    int value = top_node->data;
    s->top = top_node->next;
    free(top_node);
    s->len--;
    return value;
}

int pop_queue(Queue *q) {
    if (!q->head) return -1;
    node *head_node = q->head;
    int value = head_node->data;
    q->head = head_node->next;
    if (!q->head) q->tail = NULL;
    free(head_node);
    q->len--;
    return value;
}

void print_stack(Stack *s) {
    node *current = s->top;
    while (current) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

void print_queue(Queue *q) {
    node *current = q->head;
    while (current) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int is_empty(Stack *s) {
    return s->top == NULL;
}

int is_empty_queue(Queue *q) {
    return q->head == NULL;
}

int main() {
    Stack *s;
    Queue *q;
    init(&s);
    init_queue(&q);
    add_stack(s, 10);
    add_stack(s, 20);
    add_stack(s, 30);
    print_stack(s);
    add_queue(q, 10);
    add_queue(q, 20);
    add_queue(q, 30);
    print_queue(q);
    printf("%d\n", pop_stack(s));
    printf("%d\n", pop_queue(q));
    print_stack(s);
    print_queue(q);
    free_stack(&s);
    free_queue(&q);
    return 0;
}
