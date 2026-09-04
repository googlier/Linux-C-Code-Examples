#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Stack;

Stack* create_stack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->count = 0;
    return stack;
}

void push(Stack* stack, int item) {
    if (stack->count < SIZE) {
        stack->data[stack->count++] = item;
    }
}

int pop(Stack* stack) {
    if (stack->count > 0) {
        return stack->data[--stack->count];
    }
    return -1;
}

void free_stack(Stack* stack) {
    free(stack);
}

int main() {
    srand(time(0));
    Stack* stack = create_stack();
    for (int i = 0; i < 5; i++) {
        push(stack, rand() % 100);
    }
    printf("Stack elements:\n");
    while (stack->count > 0) {
        printf("%d ", pop(stack));
    }
    printf("\n");
    free_stack(stack);
    return 0;
}