#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
} Node;

typedef struct {
    Node *nodes;
    int count;
} Stack;

Stack* createStack() {
    Stack *stack = (Stack*)malloc(sizeof(Stack));
    stack->nodes = (Node*)malloc(SIZE * sizeof(Node));
    stack->count = 0;
    return stack;
}

int isEmpty(Stack *stack) {
    return stack->count == 0;
}

int isFull(Stack *stack) {
    return stack->count == SIZE;
}

void push(Stack *stack, int value) {
    if (isFull(stack)) {
        printf("Stack is full\n");
        return;
    }
    stack->nodes[stack->count].data = value;
    stack->count++;
}

int pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return -1;
    }
    stack->count--;
    return stack->nodes[stack->count].data;
}

int peek(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return -1;
    }
    return stack->nodes[stack->count - 1].data;
}

void freeStack(Stack *stack) {
    free(stack->nodes);
    free(stack);
}

int main() {
    srand(time(0));
    Stack *stack = createStack();
    
    for (int i = 0; i < 15; i++) {
        push(stack, rand() % 100);
    }

    printf("Top element: %d\n", peek(stack));

    while (!isEmpty(stack)) {
        printf("Popped: %d\n", pop(stack));
    }

    freeStack(stack);
    return 0;
}