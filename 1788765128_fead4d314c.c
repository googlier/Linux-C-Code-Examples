#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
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

void push(Stack* stack, int data) {
    if (stack->size >= stack->capacity) {
        stack->capacity *= 2;
        stack->nodes = (Node*)realloc(stack->nodes, stack->capacity * sizeof(Node));
    }
    stack->nodes[stack->size].data = data;
    stack->size++;
}

int pop(Stack* stack) {
    if (stack->size == 0) {
        printf("Stack is empty\n");
        return -1;
    }
    int data = stack->nodes[stack->size - 1].data;
    stack->size--;
    return data;
}

int isEmpty(Stack* stack) {
    return stack->size == 0;
}

void destroyStack(Stack* stack) {
    free(stack->nodes);
    free(stack);
}

int main() {
    srand(time(0));
    Stack* stack = createStack(5);

    for (int i = 0; i < 10; i++) {
        push(stack, rand() % 100);
    }

    while (!isEmpty(stack)) {
        printf("%d ", pop(stack));
    }

    destroyStack(stack);
    return 0;
}