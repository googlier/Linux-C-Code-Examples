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

void push(Stack* stack, int item) {
    if (stack->size >= MAX_SIZE) {
        printf("Stack Overflow\n");
        exit(1);
    }
    stack->data[stack->size++] = item;
}

int pop(Stack* stack) {
    if (stack->size == 0) {
        printf("Stack Underflow\n");
        exit(1);
    }
    return stack->data[--stack->size];
}

int is_empty(Stack* stack) {
    return stack->size == 0;
}

void delete_stack(Stack* stack) {
    free(stack);
}

int main() {
    srand(time(0));

    Stack* stack = create_stack();

    for (int i = 0; i < 10; i++) {
        push(stack, rand() % 100);
    }

    printf("Stack elements: ");
    while (!is_empty(stack)) {
        printf("%d ", pop(stack));
    }
    printf("\n");

    delete_stack(stack);

    return 0;
}