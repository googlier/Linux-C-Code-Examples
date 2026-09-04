#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} Stack;

void initStack(Stack *stack) {
    stack->size = 0;
}

int isEmpty(Stack *stack) {
    return stack->size == 0;
}

void push(Stack *stack, int value) {
    if (stack->size < MAX) {
        stack->data[stack->size++] = value;
    }
}

int pop(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->data[--stack->size];
    }
    return -1;
}

int top(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->data[stack->size - 1];
    }
    return -1;
}

int main() {
    Stack stack;
    initStack(&stack);
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        push(&stack, rand() % 100);
    }
    printf("Stack contents:\n");
    while (!isEmpty(&stack)) {
        printf("%d\n", pop(&stack));
    }
    return 0;
}