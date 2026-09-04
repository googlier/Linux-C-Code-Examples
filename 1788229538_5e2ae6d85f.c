#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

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

void push(Stack *stack, int value) {
    if (stack->count < SIZE) {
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

int main() {
    Stack myStack;
    initStack(&myStack);

    srand(time(0));

    for (int i = 0; i < 15; i++) {
        push(&myStack, rand() % 100);
    }

    printf("Popped elements: ");
    while (!isEmpty(&myStack)) {
        printf("%d ", pop(&myStack));
    }
    printf("\n");

    return 0;
}