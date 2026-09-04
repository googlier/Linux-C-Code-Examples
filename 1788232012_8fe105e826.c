#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int size;
} Stack;

Stack* createStack(int size) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->nodes = (Node*)malloc(size * sizeof(Node));
    stack->size = 0;
    return stack;
}

void push(Stack* stack, int data) {
    stack->nodes[stack->size].data = data;
    stack->size++;
}

int pop(Stack* stack) {
    if (stack->size == 0) {
        fprintf(stderr, "Stack is empty\n");
        exit(1);
    }
    stack->size--;
    return stack->nodes[stack->size].data;
}

void freeStack(Stack* stack) {
    free(stack->nodes);
    free(stack);
}

int main() {
    srand(time(NULL));

    Stack* stack = createStack(SIZE);

    for (int i = 0; i < 10; i++) {
        push(stack, rand() % 100);
    }

    while (stack->size > 0) {
        printf("%d\n", pop(stack));
    }

    freeStack(stack);

    return 0;
}