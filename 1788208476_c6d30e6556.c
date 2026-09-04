#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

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

int isFull(Stack *stack) {
    return stack->count == ARRAY_SIZE;
}

void push(Stack *stack, int item) {
    if (!isFull(stack)) {
        stack->data[stack->count++] = item;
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

int main() {
    srand(time(0));
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < 150; i++) {
        if (rand() % 2 == 0) {
            push(&stack, rand() % 100);
        } else {
            pop(&stack);
        }
    }

    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }

    return 0;
}