#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int top;
} Stack;

void initStack(Stack *stack) {
    stack->top = -1;
}

int isEmpty(Stack *stack) {
    return stack->top == -1;
}

void push(Stack *stack, int value) {
    if (stack->top < MAX_SIZE - 1) {
        stack->data[++stack->top] = value;
    }
}

int pop(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->data[stack->top--];
    }
    return -1;
}

void display(Stack *stack) {
    if (!isEmpty(stack)) {
        for (int i = stack->top; i >= 0; i--) {
            printf("%d ", stack->data[i]);
        }
        printf("\n");
    } else {
        printf("Stack is empty\n");
    }
}

int main() {
    Stack stack;
    initStack(&stack);

    srand(time(0));
    int n = rand() % 10 + 1;

    printf("Pushing %d elements to stack:\n", n);
    for (int i = 0; i < n; i++) {
        int value = rand() % 100;
        push(&stack, value);
        printf("%d ", value);
    }
    printf("\n");

    printf("Popping elements from stack:\n");
    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }
    printf("\n");

    display(&stack);

    return 0;
}