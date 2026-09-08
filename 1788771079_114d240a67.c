#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int top;
} Stack;

void initializeStack(Stack *stack) {
    stack->top = -1;
}

int isEmpty(Stack *stack) {
    return stack->top == -1;
}

int isFull(Stack *stack) {
    return stack->top == MAX_SIZE - 1;
}

void push(Stack *stack, int value) {
    if (isFull(stack)) {
        printf("Stack Overflow\n");
        exit(1);
    }
    stack->data[++stack->top] = value;
}

int pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow\n");
        exit(1);
    }
    return stack->data[stack->top--];
}

void reverseStack(Stack *stack) {
    Stack tempStack;
    initializeStack(&tempStack);

    while (!isEmpty(stack)) {
        push(&tempStack, pop(stack));
    }

    while (!isEmpty(&tempStack)) {
        push(stack, pop(&tempStack));
    }
}

int main() {
    Stack stack;
    initializeStack(&stack);

    srand(time(0));

    for (int i = 0; i < 10; i++) {
        push(&stack, rand() % 100);
    }

    printf("Original Stack:\n");
    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }

    reverseStack(&stack);

    printf("\nReversed Stack:\n");
    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }

    return 0;
}