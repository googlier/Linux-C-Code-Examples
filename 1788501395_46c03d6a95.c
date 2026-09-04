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
    if (!isFull(stack)) {
        stack->data[stack->size++] = value;
    } else {
        printf("Stack Overflow\n");
    }
}

int pop(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->data[--stack->size];
    } else {
        printf("Stack Underflow\n");
        return -1;
    }
}

int main() {
    Stack stack;
    initStack(&stack);

    srand(time(NULL));
    int randomValue;

    for (int i = 0; i < 15; i++) {
        randomValue = rand() % 100;
        push(&stack, randomValue);
    }

    printf("Stack Elements:\n");
    while (!isEmpty(&stack)) {
        printf("%d\n", pop(&stack));
    }

    return 0;
}