#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node *nodes;
    int size;
    int capacity;
} Stack;

void initStack(Stack *stack, int capacity) {
    stack->nodes = (Node *)malloc(capacity * sizeof(Node));
    stack->size = 0;
    stack->capacity = capacity;
}

int isEmpty(Stack *stack) {
    return stack->size == 0;
}

void push(Stack *stack, int data) {
    if (stack->size == stack->capacity) {
        printf("Stack overflow\n");
        exit(1);
    }
    stack->nodes[stack->size].data = data;
    stack->size++;
}

int pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack underflow\n");
        exit(1);
    }
    return stack->nodes[--stack->size].data;
}

void freeStack(Stack *stack) {
    free(stack->nodes);
}

int main() {
    Stack stack;
    initStack(&stack, 5);

    push(&stack, 10);
    push(&stack, 20);
    push(&stack, 30);

    printf("Popped: %d\n", pop(&stack));
    printf("Popped: %d\n", pop(&stack));

    freeStack(&stack);

    return 0;
}