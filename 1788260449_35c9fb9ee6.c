#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int capacity;
    int size;
    int* elements;
} Stack;

Stack* createStack(int capacity) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->capacity = capacity;
    stack->size = 0;
    stack->elements = (int*)malloc(capacity * sizeof(int));
    return stack;
}

int isEmpty(Stack* stack) {
    return stack->size == 0;
}

int isFull(Stack* stack) {
    return stack->size == stack->capacity;
}

void push(Stack* stack, int item) {
    if (isFull(stack)) {
        printf("Stack is full\n");
    } else {
        stack->elements[stack->size++] = item;
    }
}

int pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return -1;
    } else {
        return stack->elements[--stack->size];
    }
}

void deleteStack(Stack* stack) {
    free(stack->elements);
    free(stack);
}

int main() {
    srand(time(0));
    int n = rand() % MAX_SIZE + 1;
    Stack* stack = createStack(n);

    for (int i = 0; i < n; i++) {
        push(stack, rand() % 100);
    }

    printf("Stack elements: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", pop(stack));
    }
    printf("\n");

    deleteStack(stack);
    return 0;
}