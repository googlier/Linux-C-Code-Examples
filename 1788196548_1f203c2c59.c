#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data;
} Node;

typedef struct {
    Node nodes[ARRAY_SIZE];
    int count;
} Stack;

void initStack(Stack *stack) {
    stack->count = 0;
}

int isEmpty(Stack *stack) {
    return stack->count == 0;
}

void push(Stack *stack, int data) {
    if (stack->count < ARRAY_SIZE) {
        stack->nodes[stack->count].data = data;
        stack->count++;
    } else {
        printf("Stack overflow\n");
    }
}

int pop(Stack *stack) {
    if (!isEmpty(stack)) {
        int data = stack->nodes[stack->count - 1].data;
        stack->count--;
        return data;
    } else {
        printf("Stack underflow\n");
        return -1;
    }
}

int main() {
    srand(time(NULL));

    Stack stack;
    initStack(&stack);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        push(&stack, rand() % 100);
    }

    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }

    return 0;
}