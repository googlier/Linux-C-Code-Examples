#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
    int top;
} Stack;

Stack *getStackInstance() {
    static Stack stack;
    if (stack.data == NULL) {
        stack.data = (int *)malloc(MAX_SIZE * sizeof(int));
        stack.size = MAX_SIZE;
        stack.top = -1;
    }
    return &stack;
}

void push(Stack *stack, int item) {
    if (stack->top == stack->size - 1) {
        printf("Stack Overflow\n");
    } else {
        stack->data[++stack->top] = item;
    }
}

int pop(Stack *stack) {
    if (stack->top == -1) {
        printf("Stack Underflow\n");
        return -1;
    } else {
        return stack->data[stack->top--];
    }
}

int isEmpty(Stack *stack) {
    return stack->top == -1;
}

int isFull(Stack *stack) {
    return stack->top == stack->size - 1;
}

int main() {
    srand(time(NULL));
    Stack *stack = getStackInstance();

    for (int i = 0; i < 10; i++) {
        push(stack, rand() % 100);
    }

    while (!isEmpty(stack)) {
        printf("%d ", pop(stack));
    }

    return 0;
}