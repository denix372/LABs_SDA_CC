#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

typedef struct Nod {
    char data;
    struct Nod *next;
} Nod;

// Function to create a stack
Nod *creeaza() {
    Nod *dummy = malloc(sizeof(Nod));
    dummy->next = NULL;
    return dummy;
}

// Function to push an element onto the stack
void push(Nod *lista, char c) {
    Nod *nou = malloc(sizeof(Nod));
    nou->data = c;
    nou->next = lista->next;
    lista->next = nou;
}

// Function to pop an element from the stack
char pop(Nod *lista) {
    if (lista->next == NULL) {
        printf("Stiva este goală\n");
        return '\0';
    }

    Nod *p = lista->next;
    char rez = p->data;
    lista->next = p->next;
    free(p);
    return rez;
}

// Function to evaluate the precedence of operators
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// Function to perform arithmetic operations
int applyOperation(int a, int b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
        default: return 0;
    }
}

// Function to evaluate the expression
int evaluateExpression(char *expr) {
    Nod *values = creeaza();
    Nod *ops = creeaza();

    for (int i = 0; expr[i] != '\0'; i++) {
        if (isspace(expr[i])) continue;

        if (isdigit(expr[i])) {
            int val = 0;
            while (i < strlen(expr) && isdigit(expr[i])) {
                val = (val * 10) + (expr[i] - '0');
                i++;
            }
            push(values, val);
            i--;
        } else if (expr[i] == '(') {
            push(ops, expr[i]);
        } else if (expr[i] == ')') {
            while (ops->next != NULL && ops->next->data != '(') {
                int val2 = pop(values);
                int val1 = pop(values);
                char op = pop(ops);
                push(values, applyOperation(val1, val2, op));
            }
            pop(ops);
        } else {
            while (ops->next != NULL && precedence(ops->next->data) >= precedence(expr[i])) {
                int val2 = pop(values);
                int val1 = pop(values);
                char op = pop(ops);
                push(values, applyOperation(val1, val2, op));
            }
            push(ops, expr[i]);
        }
    }

    while (ops->next != NULL) {
        int val2 = pop(values);
        int val1 = pop(values);
        char op = pop(ops);
        push(values, applyOperation(val1, val2, op));
    }

    return pop(values);
}

int main() {
    char expr[100];
    printf("Introduceți expresia matematică: ");
    fgets(expr, sizeof(expr), stdin);

    int result = evaluateExpression(expr);
    printf("Rezultatul expresiei este: %d\n", result);

    return 0;
}
