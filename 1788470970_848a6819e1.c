#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int *data;
    int size;
} Array;

typedef struct {
    Array array;
} Stack;

void initStack(Stack *stack, int size) {
    stack->array.data = (int *)malloc(size * sizeof(int));
    stack->array.size = size;
}

void push(Stack *stack, int value) {
    if (stack->array.data[stack->array.size - 1] > 0) {
        stack->array.data[stack->array.size - 1]--;
    } else {
        printf("Stack overflow\n");
    }
}

int pop(Stack *stack) {
    if (stack->array.data[stack->array.size - 1] < stack->array.size - 1) {
        return stack->array.data[stack->array.size - 1]++;
    } else {
        printf("Stack underflow\n");
        return -1;
    }
}

int main() {
    srand(time(0));
    Stack stack;
    initStack(&stack, ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        push(&stack, rand() % ARRAY_SIZE);
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", pop(&stack));
    }

    free(stack.array.data);
    return 0;
}