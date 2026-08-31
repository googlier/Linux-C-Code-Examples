#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Stack;

void initStack(Stack *stack) {
    stack->count = 0;
}

int isEmpty(Stack *stack) {
    return stack->count == 0;
}

void push(Stack *stack, int value) {
    if (stack->count < ARRAY_SIZE) {
        stack->data[stack->count++] = value;
    } else {
        printf("Stack Overflow\n");
    }
}

int pop(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->data[--stack->count];
    } else {
        printf("Stack Underflow\n");
        return -1;
    }
}

int peek(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->data[stack->count - 1];
    } else {
        printf("Stack is empty\n");
        return -1;
    }
}

int main() {
    srand(time(0));
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        push(&stack, rand() % 100);
    }

    printf("Stack elements: ");
    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }

    return 0;
}