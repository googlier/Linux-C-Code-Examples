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

void destroyStack(Stack* stack) {
    free(stack);
}

int main() {
    srand(time(0));
    Stack* stack = createStack();
    int array[SIZE];

    for(int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
        push(stack, array[i]);
    }

    printf("Original array: ");
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    printf("Stack elements: ");
    while(!isEmpty(stack)) {
        printf("%d ", pop(stack));
    }
    printf("\n");

    destroyStack(stack);
    return 0;
}