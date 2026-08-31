#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Queue;

typedef struct {
    Queue queue1;
    Queue queue2;
} Stack;

void initStack(Stack *stack) {
    memset(&stack->queue1, 0, sizeof(Queue));
    memset(&stack->queue2, 0, sizeof(Queue));
}

void push(Stack *stack, int value) {
    if (stack->queue1.data[SIZE - 1] != 0) {
        for (int i = 0; i < SIZE; i++) {
            stack->queue1.data[i] = stack->queue2.data[i];
            stack->queue2.data[i] = 0;
        }
    }
    stack->queue1.data[0] = value;
}

int pop(Stack *stack) {
    int value = stack->queue1.data[0];
    for (int i = 0; i < SIZE - 1; i++) {
        stack->queue1.data[i] = stack->queue1.data[i + 1];
    }
    stack->queue1.data[SIZE - 1] = 0;
    return value;
}

int main() {
    Stack stack;
    initStack(&stack);
    push(&stack, 10);
    push(&stack, 20);
    printf("Popped: %d\n", pop(&stack));
    printf("Popped: %d\n", pop(&stack));
    return 0;
}