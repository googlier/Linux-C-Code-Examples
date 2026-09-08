#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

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

int main() {
    srand(time(NULL));
    Stack* stack = create_stack();

    for (int i = 0; i < 15; i++) {
        push(stack, rand() % 100);
    }

    printf("Popped elements: ");
    while (!is_empty(stack)) {
        printf("%d ", pop(stack));
    }

    free(stack);
    return 0;
}