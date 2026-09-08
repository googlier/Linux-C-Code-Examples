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

Stack* createStack(int capacity) {
    Stack *stack = (Stack*)malloc(sizeof(Stack));
    stack->elements = (Node*)malloc(capacity * sizeof(Node));
    stack->size = 0;
    stack->capacity = capacity;
    return stack;
}

int isEmpty(Stack *stack) {
    return stack->size == 0;
}

void push(Stack *stack, int data) {
    if (stack->size >= stack->capacity) {
        stack->capacity *= 2;
        stack->elements = (Node*)realloc(stack->elements, stack->capacity * sizeof(Node));
    }
    stack->elements[stack->size].data = data;
    stack->size++;
}

int pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return -1;
    }
    return stack->elements[--stack->size].data;
}

void destroyStack(Stack *stack) {
    free(stack->elements);
    free(stack);
}

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 1;
    Stack *stack = createStack(n);
    for (int i = 0; i < n; i++) {
        push(stack, rand() % 100);
    }
    printf("Popped element: %d\n", pop(stack));
    destroyStack(stack);
    return 0;
}