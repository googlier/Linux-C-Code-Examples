#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node nodes[SIZE];
    int count;
} Stack;

void initStack(Stack *stack) {
    stack->count = 0;
}

int isEmpty(Stack *stack) {
    return stack->count == 0;
}

int isFull(Stack *stack) {
    return stack->count == SIZE;
}

void push(Stack *stack, int value) {
    if (isFull(stack)) {
        printf("Stack Overflow\n");
        return;
    }
    stack->nodes[stack->count].value = value;
    stack->count++;
}

int pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow\n");
        return -1;
    }
    stack->count--;
    return stack->nodes[stack->count].value;
}

void printStack(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack: ");
    for (int i = 0; i < stack->count; i++) {
        printf("%d ", stack->nodes[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < 15; i++) {
        push(&stack, rand() % 100);
    }

    printStack(&stack);

    for (int i = 0; i < 10; i++) {
        int popped = pop(&stack);
        printf("Popped: %d\n", popped);
    }

    printStack(&stack);

    return 0;
}