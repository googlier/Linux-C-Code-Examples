#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} Vector;

typedef struct {
    Vector* vector;
    int capacity;
} Stack;

Stack* createStack(int capacity) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->vector = (Vector*)malloc(sizeof(Vector));
    stack->vector->data = (int*)malloc(capacity * sizeof(int));
    stack->vector->size = 0;
    stack->capacity = capacity;
    return stack;
}

int isEmpty(Stack* stack) {
    return stack->vector->size == 0;
}

void push(Stack* stack, int item) {
    if (stack->vector->size == stack->capacity) {
        printf("Stack Overflow\n");
        return;
    }
    stack->vector->data[stack->vector->size++] = item;
}

int pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow\n");
        return -1;
    }
    return stack->vector->data[--stack->vector->size];
}

int peek(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is Empty\n");
        return -1;
    }
    return stack->vector->data[stack->vector->size - 1];
}

void destroyStack(Stack* stack) {
    free(stack->vector->data);
    free(stack->vector);
    free(stack);
}

int main() {
    srand(time(0));
    Stack* stack = createStack(5);

    push(stack, rand() % MAX);
    push(stack, rand() % MAX);
    push(stack, rand() % MAX);

    printf("Popped: %d\n", pop(stack));
    printf("Peek: %d\n", peek(stack));
    printf("Popped: %d\n", pop(stack));
    printf("Popped: %d\n", pop(stack));
    printf("Popped: %d\n", pop(stack));

    destroyStack(stack);

    return 0;
}