#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->count = 0;
    return stack;
}

void push(Stack* stack, int value) {
    if (stack->count >= SIZE) {
        printf("Stack overflow\n");
        return;
    }
    stack->data[stack->count++] = value;
}

int pop(Stack* stack) {
    if (stack->count <= 0) {
        printf("Stack underflow\n");
        return -1;
    }
    return stack->data[--stack->count];
}

int peek(Stack* stack) {
    if (stack->count <= 0) {
        printf("Stack is empty\n");
        return -1;
    }
    return stack->data[stack->count - 1];
}

void destroyStack(Stack* stack) {
    free(stack);
}

int main() {
    srand(time(NULL));
    Stack* stack = createStack();
    for (int i = 0; i < 5; i++) {
        push(stack, rand() % 100);
    }
    printf("Top element: %d\n", peek(stack));
    for (int i = 0; i < 3; i++) {
        printf("Popped: %d\n", pop(stack));
    }
    destroyStack(stack);
    return 0;
}