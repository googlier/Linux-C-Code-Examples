#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node *elements;
    int count;
    int capacity;
} Stack;

Stack* createStack(int capacity) {
    Stack *stack = (Stack*)malloc(sizeof(Stack));
    stack->elements = (Node*)malloc(capacity * sizeof(Node));
    stack->count = 0;
    stack->capacity = capacity;
    return stack;
}

void push(Stack *stack, int value) {
    if (stack->count == stack->capacity) {
        stack->capacity *= 2;
        stack->elements = (Node*)realloc(stack->elements, stack->capacity * sizeof(Node));
    }
    stack->elements[stack->count].value = value;
    stack->count++;
}

int pop(Stack *stack) {
    if (stack->count == 0) {
        printf("Stack is empty\n");
        return -1;
    }
    stack->count--;
    return stack->elements[stack->count].value;
}

int isEmpty(Stack *stack) {
    return stack->count == 0;
}

void deleteStack(Stack *stack) {
    free(stack->elements);
    free(stack);
}

int main() {
    srand(time(NULL));
    Stack *stack = createStack(2);
    for (int i = 0; i < 10; i++) {
        push(stack, rand() % 100);
    }
    while (!isEmpty(stack)) {
        printf("%d\n", pop(stack));
    }
    deleteStack(stack);
    return 0;
}