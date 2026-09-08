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
        printf("Stack is full\n");
    } else {
        stack->data[++stack->top] = value;
    }
}

int pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return -1;
    } else {
        return stack->data[stack->top--];
    }
}

int peek(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return -1;
    } else {
        return stack->data[stack->top];
    }
}

int main() {
    srand(time(0));
    Stack stack;
    initStack(&stack);

    int values[SIZE];
    for (int i = 0; i < SIZE; i++) {
        values[i] = rand() % 100;
        push(&stack, values[i]);
    }

    printf("Popped values: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", pop(&stack));
    }
    printf("\n");

    return 0;
}