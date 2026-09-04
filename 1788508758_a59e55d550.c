#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node *nodes;
    int count;
    int capacity;
} Stack;

Stack* createStack() {
    Stack *stack = (Stack*)malloc(sizeof(Stack));
    stack->nodes = (Node*)malloc(sizeof(Node) * 10);
    stack->count = 0;
    stack->capacity = 10;
    return stack;
}

void push(Stack *stack, int value) {
    if (stack->count == stack->capacity) {
        stack->capacity *= 2;
        stack->nodes = (Node*)realloc(stack->nodes, sizeof(Node) * stack->capacity);
    }
    stack->nodes[stack->count].value = value;
    stack->count++;
}

int pop(Stack *stack) {
    if (stack->count == 0) {
        return -1;
    }
    int value = stack->nodes[stack->count - 1].value;
    stack->count--;
    return value;
}

void freeStack(Stack *stack) {
    free(stack->nodes);
    free(stack);
}

int main() {
    srand(time(NULL));
    Stack *stack = createStack();
    for (int i = 0; i < 10; i++) {
        push(stack, rand() % 100);
    }
    printf("Popped elements: ");
    while (stack->count > 0) {
        printf("%d ", pop(stack));
    }
    printf("\n");
    freeStack(stack);
    return 0;
}