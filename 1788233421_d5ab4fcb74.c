#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->size = 0;
    return stack;
}

int isEmpty(Stack* stack) {
    return stack->size == 0;
}

int isFull(Stack* stack) {
    return stack->size == MAX_SIZE;
}

void push(Stack* stack, int item) {
    if (isFull(stack)) {
        printf("Stack Overflow\n");
        exit(EXIT_FAILURE);
    }
    stack->data[stack->size++] = item;
}

int pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow\n");
        exit(EXIT_FAILURE);
    }
    return stack->data[--stack->size];
}

void deleteStack(Stack* stack) {
    free(stack);
}

int main() {
    srand(time(NULL));
    Stack* stack = createStack();

    for (int i = 0; i < 10; i++) {
        push(stack, rand() % 100);
    }

    printf("Popped elements: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", pop(stack));
    }

    deleteStack(stack);
    return 0;
}