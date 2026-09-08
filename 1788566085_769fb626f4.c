#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Node;

typedef struct {
    Node nodes[ARRAY_SIZE];
    int count;
} Stack;

void push(Stack *stack, int value) {
    if (stack->count < ARRAY_SIZE) {
        stack->nodes[stack->count].value = value;
        stack->count++;
    }
}

int pop(Stack *stack) {
    if (stack->count > 0) {
        stack->count--;
        return stack->nodes[stack->count].value;
    }
    return -1;
}

int main() {
    srand(time(NULL));
    Stack stack;
    stack.count = 0;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        push(&stack, rand() % 100);
    }

    while (stack.count > 0) {
        printf("%d\n", pop(&stack));
    }

    return 0;
}