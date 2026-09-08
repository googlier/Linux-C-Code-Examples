#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int *array;
    int size;
    int count;
    int *stack;
    int stack_size;
} ArrayStack;

ArrayStack* ArrayStack_create() {
    ArrayStack *stack = (ArrayStack*)malloc(sizeof(ArrayStack));
    stack->array = (int*)malloc(ARRAY_SIZE * sizeof(int));
    stack->stack = (int*)malloc(ARRAY_SIZE * sizeof(int));
    stack->size = ARRAY_SIZE;
    stack->count = 0;
    stack->stack_size = 0;
    return stack;
}

void ArrayStack_push(ArrayStack *stack, int value) {
    if (stack->count >= stack->size) {
        stack->size *= 2;
        stack->array = (int*)realloc(stack->array, stack->size * sizeof(int));
    }
    stack->array[stack->count++] = value;
    if (stack->stack_size < stack->count) {
        stack->stack[stack->stack_size++] = stack->count - 1;
    }
}

int ArrayStack_pop(ArrayStack *stack) {
    if (stack->stack_size == 0) {
        return -1; // Stack is empty
    }
    int index = stack->stack[--stack->stack_size];
    return stack->array[index--];
}

void ArrayStack_destroy(ArrayStack *stack) {
    free(stack->array);
    free(stack->stack);
    free(stack);
}

// Function to solve the problem
void solve_problem() {
    ArrayStack *stack = ArrayStack_create();
    srand(time(NULL));

    // Push random numbers onto the stack
    for (int i = 0; i < ARRAY_SIZE; i++) {
        ArrayStack_push(stack, rand() % 100);
    }

    // Pop numbers from the stack and print them
    while (stack->stack_size > 0) {
        printf("%d ", ArrayStack_pop(stack));
    }
    printf("\n");

    ArrayStack_destroy(stack);
}

int main() {
    solve_problem();
    return 0;
}