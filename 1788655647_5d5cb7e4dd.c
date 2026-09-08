#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
} Node;

typedef struct {
    Node nodes[SIZE];
    int top;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->top = -1;
    return stack;
}

int isEmpty(Stack* stack) {
    return stack->top == -1;
}

int isFull(Stack* stack) {
    return stack->top == SIZE - 1;
}

void push(Stack* stack, int item) {
    if (isFull(stack)) {
        printf("Stack Overflow\n");
        exit(1);
    }
    stack->nodes[++stack->top].data = item;
}

int pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow\n");
        exit(1);
    }
    return stack->nodes[stack->top--].data;
}

void display(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is Empty\n");
        return;
    }
    printf("Stack Elements:\n");
    for (int i = stack->top; i >= 0; i--) {
        printf("%d\n", stack->nodes[i].data);
    }
}

int main() {
    srand(time(0));
    Stack* stack = createStack();
    for (int i = 0; i < SIZE; i++) {
        push(stack, rand() % 100);
    }
    display(stack);
    while (!isEmpty(stack)) {
        printf("Popped: %d\n", pop(stack));
    }
    free(stack);
    return 0;
}