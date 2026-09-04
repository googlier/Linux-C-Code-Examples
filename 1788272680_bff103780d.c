#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Stack;

Stack* stack_create() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    if (stack == NULL) {
        return NULL;
    }
    stack->count = 0;
    return stack;
}

void stack_push(Stack* stack, int value) {
    if (stack->count < ARRAY_SIZE) {
        stack->data[stack->count++] = value;
    } else {
        printf("Stack overflow\n");
    }
}

int stack_pop(Stack* stack) {
    if (stack->count > 0) {
        return stack->data[--stack->count];
    } else {
        printf("Stack underflow\n");
        return -1;
    }
}

void stack_destroy(Stack* stack) {
    free(stack);
}

int main() {
    Stack* stack = stack_create();
    if (stack == NULL) {
        return 1;
    }

    srand(time(NULL));

    for (int i = 0; i < ARRAY_SIZE; i++) {
        int value = rand() % 100;
        stack_push(stack, value);
        printf("Pushed: %d\n", value);
    }

    printf("\nPopped values:\n");
    while (stack->count > 0) {
        int value = stack_pop(stack);
        printf("%d\n", value);
    }

    stack_destroy(stack);
    return 0;
}