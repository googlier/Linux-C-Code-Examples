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

void push(Stack* stack, int item) {
    if (is_full(stack)) {
        printf("Stack Overflow\n");
        return;
    }
    stack->data[stack->size++] = item;
}

int pop(Stack* stack) {
    if (is_empty(stack)) {
        printf("Stack Underflow\n");
        return -1;
    }
    return stack->data[--stack->size];
}

void free_stack(Stack* stack) {
    free(stack);
}

int main() {
    srand(time(0));
    Stack* stack = create_stack();
    int n = rand() % 20 + 1;

    for (int i = 0; i < n; i++) {
        push(stack, rand() % 100);
    }

    printf("Popped elements:\n");
    while (!is_empty(stack)) {
        printf("%d\n", pop(stack));
    }

    free_stack(stack);
    return 0;
}