#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *data;
    int size;
} Array;

typedef struct {
    Array array;
    int index;
} Stack;

void initStack(Stack *stack, int size) {
    stack->array.data = (int *)malloc(size * sizeof(int));
    stack->array.size = size;
    stack->index = -1;
}

void push(Stack *stack, int value) {
    stack->array.data[++stack->index] = value;
}

int pop(Stack *stack) {
    return stack->array.data[stack->index--];
}

int isEmpty(Stack *stack) {
    return stack->index == -1;
}

int main() {
    srand(time(NULL));
    int array[SIZE];
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    Stack stack;
    initStack(&stack, SIZE);

    for (int i = 0; i < SIZE; i++) {
        push(&stack, array[i]);
    }

    printf("Stack contents: ");
    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }
    printf("\n");

    free(stack.array.data);
    return 0;
}