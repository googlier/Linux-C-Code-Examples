#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Stack;

Stack* create_stack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    if (stack == NULL) {
        exit(1);
    }
    return stack;
}

void push(Stack* stack, int value) {
    if (stack->data[0] == 0) {
        stack->data[0] = value;
    } else {
        int top = stack->data[0];
        for (int i = top; i >= 0; i--) {
            stack->data[i + 1] = stack->data[i];
        }
        stack->data[0]++;
        stack->data[stack->data[0]] = value;
    }
}

int pop(Stack* stack) {
    if (stack->data[0] == 0) {
        printf("Stack is empty\n");
        exit(1);
    }
    int value = stack->data[stack->data[0]];
    stack->data[0]--;
    return value;
}

int peek(Stack* stack) {
    if (stack->data[0] == 0) {
        printf("Stack is empty\n");
        exit(1);
    }
    return stack->data[stack->data[0]];
}

void free_stack(Stack* stack) {
    free(stack);
}

int main() {
    srand(time(NULL));
    Stack* stack = create_stack();

    for (int i = 0; i < SIZE; i++) {
        push(stack, rand() % 100);
    }

    printf("Stack elements: ");
    for (int i = stack->data[0]; i >= 0; i--) {
        printf("%d ", stack->data[i]);
    }
    printf("\n");

    printf("Popped element: %d\n", pop(stack));

    printf("Top element: %d\n", peek(stack));

    free_stack(stack);
    return 0;
}