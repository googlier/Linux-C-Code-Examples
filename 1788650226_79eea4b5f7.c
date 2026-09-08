#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

typedef struct {
    Array array;
    int count;
} ArrayStack;

void initStack(ArrayStack *stack) {
    stack->count = 0;
}

int isEmpty(ArrayStack *stack) {
    return stack->count == 0;
}

void push(ArrayStack *stack, int value) {
    if (stack->count < SIZE) {
        stack->array.data[stack->count++] = value;
    } else {
        printf("Stack Overflow\n");
    }
}

int pop(ArrayStack *stack) {
    if (!isEmpty(stack)) {
        return stack->array.data[--stack->count];
    } else {
        printf("Stack Underflow\n");
        return -1;
    }
}

int peek(ArrayStack *stack) {
    if (!isEmpty(stack)) {
        return stack->array.data[stack->count - 1];
    } else {
        printf("Stack is empty\n");
        return -1;
    }
}

int main() {
    srand(time(NULL));
    ArrayStack stack;
    initStack(&stack);

    for (int i = 0; i < 5; i++) {
        push(&stack, rand() % 100);
    }

    printf("Top element: %d\n", peek(&stack));

    while (!isEmpty(&stack)) {
        printf("Popped element: %d\n", pop(&stack));
    }

    return 0;
}