#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node *elements;
    int size;
    int capacity;
} Stack;

void stack_init(Stack *stack, int initial_capacity) {
    stack->elements = (Node *)malloc(initial_capacity * sizeof(Node));
    stack->size = 0;
    stack->capacity = initial_capacity;
}

void stack_push(Stack *stack, int data) {
    if (stack->size == stack->capacity) {
        stack->capacity *= 2;
        stack->elements = (Node *)realloc(stack->elements, stack->capacity * sizeof(Node));
    }
    stack->elements[stack->size].data = data;
    stack->size++;
}

void stack_pop(Stack *stack) {
    if (stack->size > 0) {
        stack->size--;
    }
}

int stack_top(Stack *stack) {
    if (stack->size > 0) {
        return stack->elements[stack->size - 1].data;
    }
    return -1; // Error value
}

int stack_is_empty(Stack *stack) {
    return stack->size == 0;
}

void stack_destroy(Stack *stack) {
    free(stack->elements);
    stack->elements = NULL;
    stack->size = 0;
    stack->capacity = 0;
}

int main() {
    srand(time(NULL));
    Stack stack;
    stack_init(&stack, 10);

    for (int i = 0; i < 20; i++) {
        stack_push(&stack, rand() % 100);
    }

    while (!stack_is_empty(&stack)) {
        printf("Popped: %d\n", stack_top(&stack));
        stack_pop(&stack);
    }

    stack_destroy(&stack);

    return 0;
}