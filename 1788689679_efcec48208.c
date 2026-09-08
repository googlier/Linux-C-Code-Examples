#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} ArrayStack;

void initStack(ArrayStack *stack) {
    stack->count = 0;
}

int isEmpty(ArrayStack *stack) {
    return stack->count == 0;
}

void push(ArrayStack *stack, int value) {
    if (stack->count < ARRAY_SIZE) {
        stack->data[stack->count++] = value;
    } else {
        printf("Stack overflow\n");
    }
}

int pop(ArrayStack *stack) {
    if (!isEmpty(stack)) {
        return stack->data[--stack->count];
    } else {
        printf("Stack underflow\n");
        return -1;
    }
}

int main() {
    srand(time(NULL));
    ArrayStack stack;
    initStack(&stack);

    for (int i = 0; i < 15; i++) {
        push(&stack, rand() % 100);
    }

    printf("Popped elements: ");
    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }
    printf("\n");

    return 0;
}