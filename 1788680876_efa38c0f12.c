#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
} Node;

typedef struct {
    Node **elements;
    int top;
    int capacity;
} Stack;

Stack* create_stack() {
    Stack *stack = (Stack*)malloc(sizeof(Stack));
    stack->elements = (Node**)malloc(SIZE * sizeof(Node*));
    stack->top = -1;
    stack->capacity = SIZE;
    return stack;
}

void push(Stack *stack, Node *node) {
    if (stack->top == stack->capacity - 1) {
        stack->capacity *= 2;
        stack->elements = (Node**)realloc(stack->elements, stack->capacity * sizeof(Node*));
    }
    stack->elements[++stack->top] = node;
}

Node* pop(Stack *stack) {
    if (stack->top == -1) {
        return NULL;
    }
    return stack->elements[stack->top--];
}

int is_empty(Stack *stack) {
    return stack->top == -1;
}

void free_stack(Stack *stack) {
    for (int i = 0; i <= stack->top; i++) {
        free(stack->elements[i]);
    }
    free(stack->elements);
    free(stack);
}

int main() {
    srand(time(NULL));
    Stack *stack = create_stack();

    for (int i = 0; i < 5; i++) {
        Node *node = (Node*)malloc(sizeof(Node));
        node->data = rand() % 100;
        push(stack, node);
    }

    while (!is_empty(stack)) {
        Node *node = pop(stack);
        printf("%d\n", node->data);
        free(node);
    }

    free_stack(stack);
    return 0;
}