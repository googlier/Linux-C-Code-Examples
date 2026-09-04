#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[SIZE];
    int top;
    int (*push)(struct Stack *, int);
    int (*pop)(struct Stack *);
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->top = -1;
    stack->push = &push;
    stack->pop = &pop;
    return stack;
}

int push(Stack* stack, int item) {
    if (stack->top >= SIZE - 1) {
        printf("Stack Overflow\n");
        return -1;
    }
    stack->data[++stack->top] = item;
    return 0;
}

int pop(Stack* stack) {
    if (stack->top < 0) {
        printf("Stack Underflow\n");
        return -1;
    }
    return stack->data[stack->top--];
}

int main() {
    srand(time(0));
    Stack* stack = createStack();

    for (int i = 0; i < SIZE; i++) {
        push(stack, rand() % 100);
    }

    printf("Popped elements: ");
    while (stack->top != -1) {
        printf("%d ", pop(stack));
    }
    printf("\n");

    free(stack);
    return 0;
}