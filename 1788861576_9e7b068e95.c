#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->count = 0;
    return stack;
}

void push(Stack* stack, int item) {
    if (stack->count < SIZE) {
        stack->data[stack->count++] = item;
    } else {
        printf("Stack overflow\n");
    }
}

int pop(Stack* stack) {
    if (stack->count > 0) {
        return stack->data[--stack->count];
    } else {
        printf("Stack underflow\n");
        return -1;
    }
}

int isFull(Stack* stack) {
    return stack->count == SIZE;
}

int isEmpty(Stack* stack) {
    return stack->count == 0;
}

int main() {
    srand(time(0));
    Stack* stack = createStack();
    int i;

    for (i = 0; i < 15; i++) {
        if (!isFull(stack)) {
            push(stack, rand() % 100);
        } else {
            printf("Failed to push element %d\n", rand() % 100);
        }
    }

    while (!isEmpty(stack)) {
        printf("Popped: %d\n", pop(stack));
    }

    free(stack);
    return 0;
}