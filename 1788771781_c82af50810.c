#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARRAY_SIZE 10

typedef struct {
    int* array;
    int size;
} Array;

typedef struct {
    Array* array;
    int top;
} Stack;

Stack* create_stack(int size) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->array = (Array*)malloc(sizeof(Array));
    stack->array->array = (int*)malloc(size * sizeof(int));
    stack->array->size = size;
    stack->top = -1;
    return stack;
}

void push(Stack* stack, int value) {
    if (stack->top >= stack->array->size - 1) {
        printf("Stack Overflow\n");
    } else {
        stack->array->array[++stack->top] = value;
    }
}

int pop(Stack* stack) {
    if (stack->top == -1) {
        printf("Stack Underflow\n");
        return -1;
    } else {
        return stack->array->array[stack->top--];
    }
}

void destroy_stack(Stack* stack) {
    free(stack->array->array);
    free(stack->array);
    free(stack);
}

int main() {
    Stack* stack = create_stack(ARRAY_SIZE);
    push(stack, 10);
    push(stack, 20);
    push(stack, 30);
    printf("Popped: %d\n", pop(stack));
    printf("Popped: %d\n", pop(stack));
    printf("Popped: %d\n", pop(stack));
    printf("Popped: %d\n", pop(stack));
    destroy_stack(stack);
    return 0;
}