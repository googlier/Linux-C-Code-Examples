#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int size;
} Array;

typedef struct {
    Array* array;
} Stack;

Stack* create_stack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->array = (Array*)malloc(sizeof(Array));
    stack->array->size = 0;
    return stack;
}

void push(Stack* stack, int value) {
    if (stack->array->size == SIZE) {
        printf("Stack overflow\n");
        return;
    }
    stack->array->data[stack->array->size++] = value;
}

int pop(Stack* stack) {
    if (stack->array->size == 0) {
        printf("Stack underflow\n");
        return -1;
    }
    return stack->array->data[--stack->array->size];
}

void free_stack(Stack* stack) {
    free(stack->array);
    free(stack);
}

int main() {
    srand(time(0));
    Stack* stack = create_stack();
    for (int i = 0; i < SIZE; i++) {
        push(stack, rand() % 100);
    }
    while (stack->array->size > 0) {
        printf("%d ", pop(stack));
    }
    printf("\n");
    free_stack(stack);
    return 0;
}