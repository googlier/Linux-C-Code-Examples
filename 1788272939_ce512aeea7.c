#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int data;
} Node;

typedef struct {
    Node *nodes;
    int top;
} Stack;

Stack* createStack() {
    Stack *stack = (Stack*)malloc(sizeof(Stack));
    stack->nodes = (Node*)malloc(SIZE * sizeof(Node));
    stack->top = -1;
    return stack;
}

void push(Stack *stack, int data) {
    stack->nodes[++stack->top].data = data;
}

int pop(Stack *stack) {
    return stack->nodes[stack->top--].data;
}

int isEmpty(Stack *stack) {
    return stack->top == -1;
}

void printStack(Stack *stack) {
    while (!isEmpty(stack)) {
        printf("%d ", pop(stack));
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Stack *stack = createStack();

    for (int i = 0; i < 10; i++) {
        push(stack, rand() % 100);
    }

    printf("Stack contents: ");
    printStack(stack);

    return 0;
}