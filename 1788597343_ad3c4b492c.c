#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} Stack;

Stack* create_stack() {
    Stack *stack = (Stack*)malloc(sizeof(Stack));
    stack->size = 0;
    return stack;
}

int is_empty(Stack *stack) {
    return stack->size == 0;
}

int is_full(Stack *stack) {
    return stack->size == MAX;
}

void push(Stack *stack, int value) {
    if (is_full(stack)) {
        printf("Stack Overflow\n");
        exit(1);
    }
    stack->data[stack->size++] = value;
}

int pop(Stack *stack) {
    if (is_empty(stack)) {
        printf("Stack Underflow\n");
        exit(1);
    }
    return stack->data[--stack->size];
}

int peek(Stack *stack) {
    if (is_empty(stack)) {
        printf("Stack is empty\n");
        exit(1);
    }
    return stack->data[stack->size - 1];
}

void display(Stack *stack) {
    if (is_empty(stack)) {
        printf("Stack is empty\n");
        return;
    }
    for (int i = stack->size - 1; i >= 0; i--) {
        printf("%d ", stack->data[i]);
    }
    printf("\n");
}

int main() {
    Stack *stack = create_stack();
    srand(time(0));
    for (int i = 0; i < 10; i++) {
        push(stack, rand() % 100);
    }
    printf("Stack contents: ");
    display(stack);
    printf("Top element: %d\n", peek(stack));
    printf("Popped element: %d\n", pop(stack));
    printf("Stack contents after pop: ");
    display(stack);
    return 0;
}