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

int isEmpty(Stack* stack) {
    return stack->count == 0;
}

void push(Stack* stack, int item) {
    if (stack->count < SIZE) {
        stack->data[stack->count++] = item;
    } else {
        printf("Stack overflow\n");
    }
}

int pop(Stack* stack) {
    if (!isEmpty(stack)) {
        return stack->data[--stack->count];
    } else {
        printf("Stack underflow\n");
        return -1;
    }
}

int main() {
    srand(time(NULL));
    Stack* stack = createStack();
    for (int i = 0; i < 15; i++) {
        push(stack, rand() % 100);
    }
    while (!isEmpty(stack)) {
        printf("%d ", pop(stack));
    }
    free(stack);
    return 0;
}