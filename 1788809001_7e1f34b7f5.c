#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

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

void displayStack(Stack *stack) {
    printf("Stack: ");
    for (int i = stack->top; i >= 0; i--) {
        printf("%d ", stack->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Stack myStack;
    initStack(&myStack);

    for (int i = 0; i < 20; i++) {
        push(&myStack, rand() % 100);
    }

    printf("Initial Stack: \n");
    displayStack(&myStack);

    printf("Popped Elements: \n");
    for (int i = 0; i < 10; i++) {
        printf("%d ", pop(&myStack));
    }
    printf("\n");

    printf("Remaining Stack: \n");
    displayStack(&myStack);

    return 0;
}