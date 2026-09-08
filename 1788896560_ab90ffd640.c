#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int data[SIZE];
    int count;
} Stack;

void init_stack(Stack *stack) {
    stack->count = 0;
}

int is_empty(Stack *stack) {
    return stack->count == 0;
}

int is_full(Stack *stack) {
    return stack->count == SIZE;
}

void push(Stack *stack, int value) {
    if (!is_full(stack)) {
        stack->data[stack->count++] = value;
    } else {
        printf("Stack overflow\n");
    }
}

int pop(Stack *stack) {
    if (!is_empty(stack)) {
        return stack->data[--stack->count];
    } else {
        printf("Stack underflow\n");
        return -1;
    }
}

int main() {
    srand(time(NULL));
    Stack stack;
    init_stack(&stack);

    for (int i = 0; i < 150; i++) {
        push(&stack, rand() % 100);
    }

    while (!is_empty(&stack)) {
        printf("%d ", pop(&stack));
    }

    return 0;
}