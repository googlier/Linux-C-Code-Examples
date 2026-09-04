#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Stack;

void initStack(Stack *stack) {
    stack->size = 0;
}

int isEmpty(Stack *stack) {
    return stack->size == 0;
}

void push(Stack *stack, int value) {
    if (stack->size < MAX_SIZE) {
        stack->data[stack->size++] = value;
    } else {
        printf("Stack overflow!\n");
    }
}

int pop(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->data[--stack->size];
    } else {
        printf("Stack underflow!\n");
        return -1;
    }
}

int main() {
    Stack stack;
    initStack(&stack);

    push(&stack, 10);
    push(&stack, 20);
    push(&stack, 30);

    printf("Popped: %d\n", pop(&stack));
    printf("Popped: %d\n", pop(&stack));
    printf("Popped: %d\n", pop(&stack));
    printf("Popped: %d\n", pop(&stack));

    return 0;
}