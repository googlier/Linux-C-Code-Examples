#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int arr[SIZE];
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
    } else {
        stack->arr[++stack->top] = item;
    }
}

int pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow\n");
        return -1;
    } else {
        return stack->arr[stack->top--];
    }
}

void display(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is Empty\n");
    } else {
        printf("Stack elements:\n");
        for (int i = stack->top; i >= 0; i--) {
            printf("%d\n", stack->arr[i]);
        }
    }
}

int main() {
    srand(time(0));
    Stack* stack = createStack();
    for (int i = 0; i < 15; i++) {
        push(stack, rand() % 100);
    }
    display(stack);
    while (!isEmpty(stack)) {
        printf("Popped: %d\n", pop(stack));
    }
    return 0;
}