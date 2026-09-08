#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int top;
} Stack;

void initStack(Stack *stack) {
    stack->top = -1;
}

int isEmpty(Stack *stack) {
    return stack->top == -1;
}

int isFull(Stack *stack) {
    return stack->top == SIZE - 1;
}

void push(Stack *stack, int value) {
    if (isFull(stack)) {
        printf("Stack overflow\n");
        exit(1);
    }
    stack->data[++stack->top] = value;
}

int pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack underflow\n");
        exit(1);
    }
    return stack->data[stack->top--];
}

int main() {
    Stack stack;
    initStack(&stack);

    srand(time(NULL));
    int values[SIZE];
    for (int i = 0; i < SIZE; i++) {
        values[i] = rand() % 100;
        push(&stack, values[i]);
    }

    printf("Stack values: ");
    for (int i = SIZE - 1; i >= 0; i--) {
        printf("%d ", pop(&stack));
    }

    return 0;
}