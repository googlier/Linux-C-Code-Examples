#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
} Array;

typedef struct {
    Array *array;
    int size;
} ArrayStack;

void initStack(ArrayStack *stack) {
    stack->array = (Array *)malloc(sizeof(Array));
    stack->size = 0;
}

void push(ArrayStack *stack, int value) {
    stack->array->data[stack->size] = value;
    stack->size++;
}

int pop(ArrayStack *stack) {
    if (stack->size == 0) {
        return -1;
    }
    int value = stack->array->data[stack->size - 1];
    stack->size--;
    return value;
}

int isEmpty(ArrayStack *stack) {
    return stack->size == 0;
}

int main() {
    srand(time(0));
    ArrayStack stack;
    initStack(&stack);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        int value = rand() % 100;
        push(&stack, value);
        printf("Pushed: %d\n", value);
    }

    while (!isEmpty(&stack)) {
        int value = pop(&stack);
        printf("Popped: %d\n", value);
    }

    free(stack.array);
    return 0;
}