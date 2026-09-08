#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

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

int isFull(Stack* stack) {
    return stack->count == SIZE;
}

void push(Stack* stack, int item) {
    if (isFull(stack)) {
        printf("Stack overflow\n");
        return;
    }
    stack->data[stack->count++] = item;
}

int pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack underflow\n");
        return -1;
    }
    return stack->data[--stack->count];
}

int peek(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return -1;
    }
    return stack->data[stack->count - 1];
}

void deleteStack(Stack* stack) {
    free(stack);
}

int main() {
    srand(time(NULL));
    Stack* stack = createStack();

    for (int i = 0; i < 15; i++) {
        push(stack, rand() % 100);
    }

    printf("Popped elements: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", pop(stack));
    }
    printf("\n");

    deleteStack(stack);
    return 0;
}