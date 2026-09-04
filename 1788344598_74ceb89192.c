#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int array[SIZE];
    int top;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->top = -1;
    return stack;
}

int isFull(Stack* stack) {
    return stack->top == SIZE - 1;
}

int isEmpty(Stack* stack) {
    return stack->top == -1;
}

void push(Stack* stack, int value) {
    if (isFull(stack)) {
        printf("Stack Overflow\n");
    } else {
        stack->array[++stack->top] = value;
    }
}

int pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow\n");
        return -1;
    } else {
        return stack->array[stack->top--];
    }
}

int peek(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is Empty\n");
        return -1;
    } else {
        return stack->array[stack->top];
    }
}

void displayStack(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is Empty\n");
    } else {
        printf("Stack elements are: ");
        for (int i = stack->top; i >= 0; i--) {
            printf("%d ", stack->array[i]);
        }
        printf("\n");
    }
}

int main() {
    Stack* stack = createStack();
    srand(time(0));
    for (int i = 0; i < SIZE; i++) {
        push(stack, rand() % 100);
    }
    displayStack(stack);
    for (int i = 0; i < SIZE; i++) {
        pop(stack);
    }
    displayStack(stack);
    return 0;
}