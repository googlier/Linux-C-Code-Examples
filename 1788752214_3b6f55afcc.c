#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int data[SIZE];
    int count;
} Stack;

Stack* create_stack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->count = 0;
    return stack;
}

void push(Stack* stack, int value) {
    if (stack->count < SIZE) {
        stack->data[stack->count++] = value;
    }
}

int pop(Stack* stack) {
    if (stack->count > 0) {
        return stack->data[--stack->count];
    }
    return -1;
}

int is_empty(Stack* stack) {
    return stack->count == 0;
}

int main() {
    srand(time(NULL));
    Stack* stack = create_stack();

    for (int i = 0; i < 10; i++) {
        push(stack, rand() % 100);
    }

    printf("Stack contents:\n");
    while (!is_empty(stack)) {
        printf("%d\n", pop(stack));
    }

    free(stack);
    return 0;
}