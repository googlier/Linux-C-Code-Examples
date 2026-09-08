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

Stack* create_stack(int initial_capacity) {
    Stack *stack = (Stack*)malloc(sizeof(Stack));
    stack->nodes = (Node*)malloc(initial_capacity * sizeof(Node));
    stack->count = 0;
    stack->capacity = initial_capacity;
    return stack;
}

void push(Stack *stack, int value) {
    if (stack->count == stack->capacity) {
        stack->capacity *= 2;
        stack->nodes = (Node*)realloc(stack->nodes, stack->capacity * sizeof(Node));
    }
    stack->nodes[stack->count].value = value;
    stack->count++;
}

int pop(Stack *stack) {
    if (stack->count == 0) {
        printf("Stack is empty\n");
        return -1;
    }
    int value = stack->nodes[stack->count - 1].value;
    stack->count--;
    return value;
}

void destroy_stack(Stack *stack) {
    free(stack->nodes);
    free(stack);
}

int main() {
    srand(time(NULL));
    Stack *stack = create_stack(2);
    for (int i = 0; i < 10; i++) {
        push(stack, rand() % 100);
    }
    printf("Popped values:\n");
    while (stack->count > 0) {
        printf("%d\n", pop(stack));
    }
    destroy_stack(stack);
    return 0;
}