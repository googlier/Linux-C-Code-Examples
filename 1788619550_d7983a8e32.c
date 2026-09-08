#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node *elements;
    int size;
    int capacity;
} Stack;

Stack* create_stack() {
    Stack *stack = (Stack *)malloc(sizeof(Stack));
    stack->elements = (Node *)malloc(10 * sizeof(Node));
    stack->size = 0;
    stack->capacity = 10;
    return stack;
}

void push(Stack *stack, int value) {
    if (stack->size == stack->capacity) {
        stack->capacity *= 2;
        stack->elements = (Node *)realloc(stack->elements, stack->capacity * sizeof(Node));
    }
    stack->elements[stack->size].value = value;
    stack->size++;
}

int pop(Stack *stack) {
    if (stack->size == 0) {
        printf("Stack is empty\n");
        exit(1);
    }
    int value = stack->elements[stack->size - 1].value;
    stack->size--;
    return value;
}

void free_stack(Stack *stack) {
    free(stack->elements);
    free(stack);
}

int main() {
    Stack *stack = create_stack();
    push(stack, 10);
    push(stack, 20);
    push(stack, 30);
    printf("Popped: %d\n", pop(stack));
    printf("Popped: %d\n", pop(stack));
    printf("Popped: %d\n", pop(stack));
    free_stack(stack);
    return 0;
}