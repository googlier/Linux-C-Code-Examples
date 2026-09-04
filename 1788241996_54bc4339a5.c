#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} Stack;

void initStack(Stack *stack) {
    stack->size = 0;
}

int isEmpty(Stack *stack) {
    return stack->size == 0;
}

int isFull(Stack *stack) {
    return stack->size == MAX;
}

void push(Stack *stack, int item) {
    if (isFull(stack)) {
        printf("Stack overflow\n");
    } else {
        stack->data[stack->size++] = item;
    }
}

int pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack underflow\n");
        return -1;
    } else {
        return stack->data[--stack->size];
    }
}

void printStack(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
    } else {
        for (int i = stack->size - 1; i >= 0; i--) {
            printf("%d ", stack->data[i]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < 10; i++) {
        push(&stack, rand() % 100);
    }

    printf("Stack after pushing elements:\n");
    printStack(&stack);

    for (int i = 0; i < 5; i++) {
        int popped = pop(&stack);
        if (popped != -1) {
            printf("Popped element: %d\n", popped);
        }
    }

    printf("Stack after popping elements:\n");
    printStack(&stack);

    return 0;
}