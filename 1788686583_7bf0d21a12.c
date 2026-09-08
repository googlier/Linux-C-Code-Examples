#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int size;
    int capacity;
} Stack;

Stack* createStack(int capacity) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->nodes = (Node*)malloc(capacity * sizeof(Node));
    stack->size = 0;
    stack->capacity = capacity;
    return stack;
}

void push(Stack* stack, int value) {
    if (stack->size == stack->capacity) {
        stack->capacity *= 2;
        stack->nodes = (Node*)realloc(stack->nodes, stack->capacity * sizeof(Node));
    }
    stack->nodes[stack->size].value = value;
    stack->size++;
}

int pop(Stack* stack) {
    if (stack->size == 0) {
        fprintf(stderr, "Stack is empty\n");
        exit(1);
    }
    return stack->nodes[--stack->size].value;
}

int isEmpty(Stack* stack) {
    return stack->size == 0;
}

void deleteStack(Stack* stack) {
    free(stack->nodes);
    free(stack);
}

int main() {
    srand(time(NULL));
    Stack* stack = createStack(MAX_SIZE);
    for (int i = 0; i < 20; i++) {
        push(stack, rand() % 100);
    }
    printf("Stack elements: ");
    while (!isEmpty(stack)) {
        printf("%d ", pop(stack));
    }
    printf("\n");
    deleteStack(stack);
    return 0;
}