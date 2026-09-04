#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_SIZE 10

typedef struct {
    int data[MAX_SIZE];
    int size;
} Stack;

Stack* stack_create() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->size = 0;
    return stack;
}

void stack_push(Stack* stack, int value) {
    if (stack->size < MAX_SIZE) {
        stack->data[stack->size++] = value;
    } else {
        printf("Stack overflow\n");
    }
}

int stack_pop(Stack* stack) {
    if (stack->size > 0) {
        return stack->data[--stack->size];
    } else {
        printf("Stack underflow\n");
        return -1;
    }
}

void stack_destroy(Stack* stack) {
    free(stack);
}

// Problem: Generate a random number between 1 and 100 and push it to a stack. Then pop and print the numbers until the stack is empty.

int main() {
    srand(time(NULL));
    Stack* stack = stack_create();
    
    for (int i = 0; i < 10; i++) {
        int random_number = rand() % 100 + 1;
        stack_push(stack, random_number);
    }
    
    while (stack->size > 0) {
        printf("Popped: %d\n", stack_pop(stack));
    }
    
    stack_destroy(stack);
    return 0;
}