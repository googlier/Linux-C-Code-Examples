#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *data;
    int size;
} Stack;

Stack* createStack() {
    Stack *stack = (Stack*)malloc(sizeof(Stack));
    stack->data = (int*)malloc(MAX_SIZE * sizeof(int));
    stack->size = 0;
    return stack;
}

void push(Stack *stack, int item) {
    stack->data[stack->size++] = item;
}

int pop(Stack *stack) {
    if (stack->size == 0) {
        printf("Stack is empty\n");
        return -1;
    }
    return stack->data[--stack->size];
}

int isFull(Stack *stack) {
    return stack->size == MAX_SIZE;
}

int isEmpty(Stack *stack) {
    return stack->size == 0;
}

void deleteStack(Stack *stack) {
    free(stack->data);
    free(stack);
}

int main() {
    srand(time(NULL));
    Stack *stack = createStack();
    for (int i = 0; i < 10; i++) {
        push(stack, rand() % 100);
    }
    while (!isEmpty(stack)) {
        printf("%d ", pop(stack));
    }
    deleteStack(stack);
    return 0;
}