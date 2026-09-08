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

void push(Stack *stack, int item) {
    if (stack->size < MAX) {
        stack->data[stack->size++] = item;
    } else {
        printf("Stack Overflow\n");
    }
}

int pop(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->data[--stack->size];
    } else {
        printf("Stack Underflow\n");
        return -1;
    }
}

int main() {
    srand(time(0));
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < 5; i++) {
        push(&stack, rand() % 100);
    }

    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }

    return 0;
}