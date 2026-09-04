#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Stack;

Stack* create_stack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->size = 0;
    return stack;
}

int is_empty(Stack* stack) {
    return stack->size == 0;
}

void push(Stack* stack, int value) {
    if (stack->size < MAX_SIZE) {
        stack->data[stack->size++] = value;
    }
}

int pop(Stack* stack) {
    if (!is_empty(stack)) {
        return stack->data[--stack->size];
    }
    return -1;
}

int peek(Stack* stack) {
    if (!is_empty(stack)) {
        return stack->data[stack->size - 1];
    }
    return -1;
}

void delete_stack(Stack* stack) {
    free(stack);
}

int main() {
    Stack* stack = create_stack();
    push(stack, 10);
    push(stack, 20);
    printf("Top element: %d\n", peek(stack));
    printf("Popped element: %d\n", pop(stack));
    printf("Top element after pop: %d\n", peek(stack));
    delete_stack(stack);
    return 0;
}