#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX 10

typedef struct {
    int data[MAX];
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
    return stack->size == MAX;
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

// Problem: Implement a program that generates a random number between 1 and 100 and uses a stack to store the numbers.
// The program should push the random numbers onto the stack and then pop them off in reverse order.

int main() {
    srand(time(0));
    Stack* stack = create_stack();

    for (int i = 0; i < 10; i++) {
        int num = rand() % 100 + 1;
        push(stack, num);
    }

    printf("Popping numbers from stack:\n");
    while (!is_empty(stack)) {
        printf("%d ", pop(stack));
    }

    free(stack);
    return 0;
}