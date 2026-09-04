#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->size = 0;
    return stack;
}

void push(Stack* stack, int item) {
    if (stack->size < MAX) {
        stack->data[stack->size++] = item;
    }
}

int pop(Stack* stack) {
    if (stack->size > 0) {
        return stack->data[--stack->size];
    }
    return -1; // Error
}

int isFull(Stack* stack) {
    return stack->size == MAX;
}

int isEmpty(Stack* stack) {
    return stack->size == 0;
}

int main() {
    Stack* stack = createStack();
    push(stack, 10);
    push(stack, 20);
    push(stack, 30);
    printf("Popped: %d\n", pop(stack));
    printf("Popped: %d\n", pop(stack));
    printf("Popped: %d\n", pop(stack));
    printf("Popped: %d\n", pop(stack)); // Error case
    return 0;
}