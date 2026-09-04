#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

void push(Stack *stack, int value) {
    if (!isFull(stack)) {
        stack->data[stack->size++] = value;
    }
}

int pop(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->data[--stack->size];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    Stack stack;
    initStack(&stack);

    int operations = rand() % 10 + 1;
    for (int i = 0; i < operations; i++) {
        if (rand() % 2 == 0) {
            int value = rand() % 100;
            push(&stack, value);
            printf("Pushed %d\n", value);
        } else {
            int value = pop(&stack);
            if (value != -1) {
                printf("Popped %d\n", value);
            } else {
                printf("Stack is empty\n");
            }
        }
    }

    return 0;
}