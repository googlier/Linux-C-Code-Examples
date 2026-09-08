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
} Stack;

void stack_init(Stack *stack) {
    stack->array.data = (int *)malloc(ARRAY_SIZE * sizeof(int));
    stack->array.size = 0;
}

void stack_push(Stack *stack, int value) {
    if (stack->array.size < ARRAY_SIZE) {
        stack->array.data[stack->array.size++] = value;
    }
}

int stack_pop(Stack *stack) {
    if (stack->array.size > 0) {
        return stack->array.data[--stack->array.size];
    }
    return -1; // Return -1 for empty stack
}

int stack_is_empty(Stack *stack) {
    return stack->array.size == 0;
}

void free_stack(Stack *stack) {
    free(stack->array.data);
}

int main() {
    srand(time(0));
    Stack stack;
    stack_init(&stack);

    for (int i = 0; i < 20; i++) {
        stack_push(&stack, rand() % 100);
    }

    printf("Popped values: ");
    while (!stack_is_empty(&stack)) {
        printf("%d ", stack_pop(&stack));
    }

    free_stack(&stack);
    return 0;
}