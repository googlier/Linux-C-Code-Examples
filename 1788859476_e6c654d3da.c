#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int count;
} Stack;

void initStack(Stack *stack) {
    stack->count = 0;
}

int isEmpty(Stack *stack) {
    return stack->count == 0;
}

void push(Stack *stack, int item) {
    if (stack->count < MAX_SIZE) {
        stack->data[stack->count++] = item;
    }
}

int pop(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->data[--stack->count];
    }
    return -1;
}

void displayStack(Stack *stack) {
    if (!isEmpty(stack)) {
        for (int i = stack->count - 1; i >= 0; i--) {
            printf("%d ", stack->data[i]);
        }
        printf("\n");
    } else {
        printf("Stack is empty\n");
    }
}

int main() {
    srand(time(0));
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < 10; i++) {
        push(&stack, rand() % 100);
    }

    printf("Original Stack: ");
    displayStack(&stack);

    int popItem = pop(&stack);
    printf("Popped Item: %d\n", popItem);

    printf("Stack after pop: ");
    displayStack(&stack);

    return 0;
}