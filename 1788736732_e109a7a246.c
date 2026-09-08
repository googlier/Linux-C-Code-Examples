#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Stack;

void initStack(Stack *stack) {
    stack->size = 0;
}

int isEmpty(Stack *stack) {
    return stack->size == 0;
}

int isFull(Stack *stack) {
    return stack->size == MAX_SIZE;
}

void push(Stack *stack, int value) {
    if (isFull(stack)) {
        printf("Stack overflow\n");
        exit(1);
    }
    stack->data[stack->size++] = value;
}

int pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack underflow\n");
        exit(1);
    }
    return stack->data[--stack->size];
}

int main() {
    srand(time(NULL));
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < 15; i++) {
        push(&stack, rand() % 100);
    }

    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }

    return 0;
}