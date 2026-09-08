#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node *elements;
    int size;
    int capacity;
} Stack;

Stack* create_stack() {
    Stack *stack = (Stack*)malloc(sizeof(Stack));
    stack->elements = (Node*)malloc(4 * sizeof(Node));
    stack->size = 0;
    stack->capacity = 4;
    return stack;
}

void push(Stack *stack, int value) {
    if (stack->size == stack->capacity) {
        stack->capacity *= 2;
        stack->elements = (Node*)realloc(stack->elements, stack->capacity * sizeof(Node));
    }
    stack->elements[stack->size].value = value;
    stack->size++;
}

int pop(Stack *stack) {
    if (stack->size == 0) {
        printf("Stack is empty\n");
        return -1;
    }
    int value = stack->elements[stack->size - 1].value;
    stack->size--;
    if (stack->size <= stack->capacity / 4) {
        stack->capacity /= 2;
        stack->elements = (Node*)realloc(stack->elements, stack->capacity * sizeof(Node));
    }
    return value;
}

void free_stack(Stack *stack) {
    free(stack->elements);
    free(stack);
}

int main() {
    srand(time(NULL));
    Stack *stack = create_stack();
    for (int i = 0; i < 10; i++) {
        push(stack, rand() % 100);
    }
    while (stack->size > 0) {
        printf("%d ", pop(stack));
    }
    printf("\n");
    free_stack(stack);
    return 0;
}