#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

int isFull(Stack *stack) {
    return stack->size == MAX_SIZE;
}

void push(Stack *stack, int item) {
    if (isFull(stack)) {
        printf("Stack Overflow\n");
        exit(EXIT_FAILURE);
    }
    stack->data[stack->size++] = item;
}

int pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow\n");
        exit(EXIT_FAILURE);
    }
    return stack->data[--stack->size];
}

int peek(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack is Empty\n");
        exit(EXIT_FAILURE);
    }
    return stack->data[stack->size - 1];
}

int main() {
    srand(time(0));
    int n = rand() % 100 + 1;
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < n; i++) {
        push(&stack, rand() % 100);
    }

    printf("Popped elements: ");
    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }
    printf("\n");

    return 0;
}