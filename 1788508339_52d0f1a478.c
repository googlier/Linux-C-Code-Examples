#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int data[SIZE];
    int count;
} Stack;

void initStack(Stack *stack) {
    stack->count = 0;
}

int isEmpty(Stack *stack) {
    return stack->count == 0;
}

int isFull(Stack *stack) {
    return stack->count == SIZE;
}

void push(Stack *stack, int value) {
    if (!isFull(stack)) {
        stack->data[stack->count++] = value;
    } else {
        printf("Stack overflow\n");
    }
}

int pop(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->data[--stack->count];
    } else {
        printf("Stack underflow\n");
        return -1;
    }
}

int main() {
    srand(time(NULL));
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < 15; i++) {
        push(&stack, rand() % 100);
    }

    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }

    return 0;
}