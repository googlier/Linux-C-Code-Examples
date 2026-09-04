#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int size;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->size = 0;
    return stack;
}

void push(Stack* stack, int value) {
    if (stack->size < SIZE) {
        stack->data[stack->size++] = value;
    } else {
        printf("Stack overflow\n");
    }
}

int pop(Stack* stack) {
    if (stack->size > 0) {
        return stack->data[--stack->size];
    } else {
        printf("Stack underflow\n");
        return -1;
    }
}

int isEmpty(Stack* stack) {
    return stack->size == 0;
}

void destroyStack(Stack* stack) {
    free(stack);
}

int main() {
    srand(time(0));
    Stack* stack = createStack();
    for (int i = 0; i < 15; i++) {
        push(stack, rand() % 100);
    }
    while (!isEmpty(stack)) {
        printf("%d ", pop(stack));
    }
    destroyStack(stack);
    return 0;
}