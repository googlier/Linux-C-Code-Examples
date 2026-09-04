#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int top;
} Stack;

Stack* create_stack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->top = -1;
    return stack;
}

int is_full(Stack* stack) {
    return stack->top == ARRAY_SIZE - 1;
}

int is_empty(Stack* stack) {
    return stack->top == -1;
}

void push(Stack* stack, int item) {
    if (is_full(stack)) {
        printf("Stack Overflow\n");
        exit(1);
    }
    stack->data[++stack->top] = item;
}

int pop(Stack* stack) {
    if (is_empty(stack)) {
        printf("Stack Underflow\n");
        exit(1);
    }
    return stack->data[stack->top--];
}

int peek(Stack* stack) {
    if (is_empty(stack)) {
        printf("Stack is Empty\n");
        exit(1);
    }
    return stack->data[stack->top];
}

void delete_stack(Stack* stack) {
    free(stack);
}

int main() {
    srand(time(0));
    Stack* stack = create_stack();
    int i;

    for (i = 0; i < ARRAY_SIZE; i++) {
        push(stack, rand() % 100);
    }

    printf("Popped elements: ");
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", pop(stack));
    }

    printf("\n");

    delete_stack(stack);

    return 0;
}