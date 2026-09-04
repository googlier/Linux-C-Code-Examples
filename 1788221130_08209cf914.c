#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Data;

typedef struct {
    Data* data;
    int size;
    int capacity;
} Stack;

Stack* stack_create() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->data = (Data*)malloc(1 * sizeof(Data));
    stack->size = 0;
    stack->capacity = 1;
    return stack;
}

void stack_push(Stack* stack, int value) {
    if (stack->size == stack->capacity) {
        stack->capacity *= 2;
        stack->data = (Data*)realloc(stack->data, stack->capacity * sizeof(Data));
    }
    stack->data[stack->size].value = value;
    stack->size++;
}

int stack_pop(Stack* stack) {
    if (stack->size == 0) {
        printf("Stack is empty\n");
        return -1;
    }
    int value = stack->data[stack->size - 1].value;
    stack->size--;
    if (stack->size > 0 && stack->size == stack->capacity / 4) {
        stack->capacity /= 2;
        stack->data = (Data*)realloc(stack->data, stack->capacity * sizeof(Data));
    }
    return value;
}

void stack_destroy(Stack* stack) {
    free(stack->data);
    free(stack);
}

int main() {
    Stack* stack = stack_create();
    stack_push(stack, 10);
    stack_push(stack, 20);
    stack_push(stack, 30);
    printf("Popped: %d\n", stack_pop(stack));
    printf("Popped: %d\n", stack_pop(stack));
    printf("Popped: %d\n", stack_pop(stack));
    printf("Popped: %d\n", stack_pop(stack));
    stack_destroy(stack);
    return 0;
}