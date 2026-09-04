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
    } else {
        stack->data[++stack->top] = value;
    }
}

int pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack underflow\n");
        return -1;
    } else {
        return stack->data[stack->top--];
    }
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void reverseStack(Stack *stack) {
    int temp[SIZE];
    int i;

    while (!isEmpty(stack)) {
        temp[i++] = pop(stack);
    }

    for (int j = 0; j < i; j++) {
        push(stack, temp[j]);
    }
}

int main() {
    srand(time(0));

    Stack stack;
    initStack(&stack);

    for (int i = 0; i < SIZE; i++) {
        push(&stack, rand() % 100);
    }

    printf("Original stack: ");
    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }
    printf("\n");

    reverseStack(&stack);

    printf("Reversed stack: ");
    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }
    printf("\n");

    return 0;
}