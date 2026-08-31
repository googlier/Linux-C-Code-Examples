#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

typedef struct {
    int data[MAX_LENGTH];
    int count;
} Stack;

void initStack(Stack *stack) {
    stack->count = 0;
}

int isEmpty(Stack *stack) {
    return stack->count == 0;
}

int isFull(Stack *stack) {
    return stack->count == MAX_LENGTH;
}

void push(Stack *stack, int value) {
    if (!isFull(stack)) {
        stack->data[stack->count++] = value;
    }
}

int pop(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->data[--stack->count];
    }
    return -1;
}

int main() {
    Stack stack;
    initStack(&stack);

    srand(time(0));
    int randomNumbers[10];
    for (int i = 0; i < 10; i++) {
        randomNumbers[i] = rand() % 100;
        push(&stack, randomNumbers[i]);
    }

    printf("Random numbers popped from stack:\n");
    for (int i = 0; i < 10; i++) {
        printf("%d ", pop(&stack));
    }

    return 0;
}