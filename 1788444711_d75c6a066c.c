#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} Array;

typedef struct {
    Array *array;
    int *stack;
    int top;
} Stack;

void initializeArray(Array *arr, int size) {
    arr->data = (int *)malloc(size * sizeof(int));
    arr->size = size;
}

void initializeStack(Stack *stack, Array *arr) {
    stack->array = arr;
    stack->stack = (int *)malloc(arr->size * sizeof(int));
    stack->top = -1;
}

void push(Stack *stack, int value) {
    if (stack->top < stack->array->size - 1) {
        stack->stack[++stack->top] = value;
    }
}

int pop(Stack *stack) {
    if (stack->top >= 0) {
        return stack->stack[stack->top--];
    }
    return -1;
}

int main() {
    srand(time(0));
    Array array;
    Stack stack;
    int i;

    initializeArray(&array, ARRAY_SIZE);
    initializeStack(&stack, &array);

    for (i = 0; i < ARRAY_SIZE; i++) {
        array.data[i] = rand() % 100;
        push(&stack, array.data[i]);
    }

    printf("Array elements: ");
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array.data[i]);
    }
    printf("\n");

    printf("Stack elements: ");
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", pop(&stack));
    }
    printf("\n");

    free(array.data);
    free(stack.stack);

    return 0;
}