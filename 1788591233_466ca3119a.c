#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int top;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->top = -1;
    return stack;
}

int isEmpty(Stack* stack) {
    return stack->top == -1;
}

void push(Stack* stack, int item) {
    stack->data[++stack->top] = item;
}

int pop(Stack* stack) {
    return stack->data[stack->top--];
}

int peek(Stack* stack) {
    return stack->data[stack->top];
}

int main() {
    srand(time(0));
    int array[SIZE];
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    Stack* stack = createStack();
    for (int i = 0; i < SIZE; i++) {
        push(stack, array[i]);
    }

    printf("Stack elements: ");
    while (!isEmpty(stack)) {
        printf("%d ", pop(stack));
    }

    free(stack);
    return 0;
}