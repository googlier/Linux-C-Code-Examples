#include <stdio.h>
#include <stdlib.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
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

void push(Stack* stack, int value) {
    if (stack->size < ARRAY_SIZE) {
        stack->data[stack->size++] = value;
    } else {
        printf("Stack overflow\n");
    }
}

int pop(Stack* stack) {
    if (!is_empty(stack)) {
        return stack->data[--stack->size];
    } else {
        printf("Stack underflow\n");
        return -1;
    }
}

void print_stack(Stack* stack) {
    for (int i = stack->size - 1; i >= 0; i--) {
        printf("%d ", stack->data[i]);
    }
    printf("\n");
}

int main() {
    Stack* stack = create_stack();
    push(stack, 1);
    push(stack, 2);
    push(stack, 3);
    print_stack(stack);
    pop(stack);
    print_stack(stack);
    free(stack);
    return 0;
}