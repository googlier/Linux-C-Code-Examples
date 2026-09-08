#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int top;
} Stack;

void initStack(Stack *stack) {
    stack->top = -1;
}

int isEmpty(Stack *stack) {
    return stack->top == -1;
}

int isFull(Stack *stack) {
    return stack->top == SIZE - 1;
}

void push(Stack *stack, int value) {
    if (!isFull(stack)) {
        stack->data[++stack->top] = value;
    } else {
        printf("Stack is full!\n");
    }
}

int pop(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->data[stack->top--];
    } else {
        printf("Stack is empty!\n");
        return -1;
    }
}

int peek(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->data[stack->top];
    } else {
        printf("Stack is empty!\n");
        return -1;
    }
}

void displayStack(Stack *stack) {
    if (!isEmpty(stack)) {
        for (int i = stack->top; i >= 0; i--) {
            printf("%d ", stack->data[i]);
        }
        printf("\n");
    } else {
        printf("Stack is empty!\n");
    }
}

int main() {
    srand(time(0));

    Stack stack;
    initStack(&stack);

    for (int i = 0; i < SIZE; i++) {
        push(&stack, rand() % 100);
    }

    printf("Stack contents before sorting:\n");
    displayStack(&stack);

    Stack tempStack;
    initStack(&tempStack);

    while (!isEmpty(&stack)) {
        int max = peek(&stack);
        while (!isEmpty(&stack)) {
            int temp = pop(&stack);
            if (temp > max) {
                push(&tempStack, max);
                max = temp;
            } else {
                push(&tempStack, temp);
            }
        }
        push(&stack, max);
        while (!isEmpty(&tempStack)) {
            push(&stack, pop(&tempStack));
        }
    }

    printf("Stack contents after sorting:\n");
    displayStack(&stack);

    return 0;
}