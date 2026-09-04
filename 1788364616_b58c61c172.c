#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node* data;
    int size;
    int capacity;
} Stack;

Stack* createStack(int capacity) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->data = (Node*)malloc(capacity * sizeof(Node));
    stack->size = 0;
    stack->capacity = capacity;
    return stack;
}

void push(Stack* stack, int value) {
    if (stack->size == stack->capacity) {
        stack->capacity *= 2;
        stack->data = (Node*)realloc(stack->data, stack->capacity * sizeof(Node));
    }
    stack->data[stack->size].value = value;
    stack->size++;
}

int pop(Stack* stack) {
    if (stack->size == 0) {
        fprintf(stderr, "Stack underflow\n");
        return -1;
    }
    int value = stack->data[stack->size - 1].value;
    stack->size--;
    return value;
}

int isEmpty(Stack* stack) {
    return stack->size == 0;
}

void deleteStack(Stack* stack) {
    free(stack->data);
    free(stack);
}

int main() {
    srand(time(NULL));
    Stack* stack = createStack(5);
    for (int i = 0; i < 10; i++) {
        push(stack, rand() % 100);
    }
    while (!isEmpty(stack)) {
        printf("%d ", pop(stack));
    }
    deleteStack(stack);
    return 0;
}