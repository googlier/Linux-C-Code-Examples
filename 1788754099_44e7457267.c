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
    }
}

int pop(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->data[--stack->size];
    }
    return -1; // Return -1 if stack is empty
}

int main() {
    Stack stack;
    initStack(&stack);

    srand(time(NULL));
    int randomValue = rand() % 100;

    push(&stack, randomValue);
    printf("Pushed value: %d\n", randomValue);

    int poppedValue = pop(&stack);
    printf("Popped value: %d\n", poppedValue);

    return 0;
}