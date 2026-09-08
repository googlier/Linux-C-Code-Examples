#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int size;
} Array;

typedef struct {
    Array array;
} Stack;

void initStack(Stack *stack) {
    stack->array.size = 0;
}

int isEmpty(Stack *stack) {
    return stack->array.size == 0;
}

void push(Stack *stack, int value) {
    if (stack->array.size < SIZE) {
        stack->array.data[stack->array.size++] = value;
    } else {
        printf("Stack Overflow\n");
    }
}

int pop(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->array.data[--stack->array.size];
    } else {
        printf("Stack Underflow\n");
        return -1;
    }
}

int main() {
    Stack stack;
    initStack(&stack);

    srand(time(NULL));
    for (int i = 0; i < 15; i++) {
        push(&stack, rand() % 100);
    }

    printf("Stack contents:\n");
    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }

    return 0;
}