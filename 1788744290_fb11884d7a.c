#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Stack;

Stack* create_stack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->size = 0;
    return stack;
}

int is_empty(Stack* stack) {
    return stack->size == 0;
}

int is_full(Stack* stack) {
    return stack->size == MAX_SIZE;
}

void push(Stack* stack, int value) {
    if (is_full(stack)) {
        printf("Stack overflow!\n");
        return;
    }
    stack->data[stack->size++] = value;
}

int pop(Stack* stack) {
    if (is_empty(stack)) {
        printf("Stack underflow!\n");
        return -1;
    }
    return stack->data[--stack->size];
}

void print_stack(Stack* stack) {
    if (is_empty(stack)) {
        printf("Stack is empty!\n");
        return;
    }
    for (int i = stack->size - 1; i >= 0; i--) {
        printf("%d ", stack->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Stack* stack = create_stack();
    for (int i = 0; i < 15; i++) {
        push(stack, rand() % 100);
    }
    printf("Stack elements: ");
    print_stack(stack);
    while (!is_empty(stack)) {
        printf("Popped element: %d\n", pop(stack));
    }
    free(stack);
    return 0;
}