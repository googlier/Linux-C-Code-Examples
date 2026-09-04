#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

typedef struct {
    Array array;
    int top;
} Stack;

Stack *createStack(int size) {
    Stack *stack = (Stack *)malloc(sizeof(Stack));
    stack->array.data = (int *)malloc(size * sizeof(int));
    stack->array.size = size;
    stack->top = -1;
    return stack;
}

int isFull(Stack *stack) {
    return stack->top == stack->array.size - 1;
}

int isEmpty(Stack *stack) {
    return stack->top == -1;
}

void push(Stack *stack, int item) {
    if (isFull(stack)) {
        printf("Stack Overflow\n");
        return;
    }
    stack->array.data[++stack->top] = item;
}

int pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow\n");
        return -1;
    }
    return stack->array.data[stack->top--];
}

int peek(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack is Empty\n");
        return -1;
    }
    return stack->array.data[stack->top];
}

void freeStack(Stack *stack) {
    free(stack->array.data);
    free(stack);
}

int main() {
    srand(time(0));
    int size = rand() % ARRAY_SIZE + 1;
    Stack *stack = createStack(size);

    for (int i = 0; i < size; i++) {
        push(stack, rand() % 100);
    }

    printf("Stack Elements: ");
    while (!isEmpty(stack)) {
        printf("%d ", pop(stack));
    }
    printf("\n");

    freeStack(stack);
    return 0;
}