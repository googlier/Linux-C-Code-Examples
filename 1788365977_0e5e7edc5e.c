#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Stack;

Stack* createStack() {
    Stack *stack = (Stack*)malloc(sizeof(Stack));
    stack->count = 0;
    return stack;
}

int isEmpty(Stack *stack) {
    return stack->count == 0;
}

void push(Stack *stack, int item) {
    if (stack->count == SIZE) {
        printf("Stack overflow\n");
        return;
    }
    stack->data[stack->count++] = item;
}

int pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack underflow\n");
        return -1;
    }
    return stack->data[--stack->count];
}

int main() {
    srand(time(NULL));
    Stack *stack = createStack();

    for (int i = 0; i < SIZE; i++) {
        push(stack, rand() % 100);
    }

    printf("Popped elements: ");
    while (!isEmpty(stack)) {
        printf("%d ", pop(stack));
    }
    printf("\n");

    free(stack);
    return 0;
}