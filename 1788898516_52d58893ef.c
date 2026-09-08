#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int data;
} Element;

typedef struct {
    Element *elements;
    int size;
    int capacity;
} Stack;

Stack* create_stack() {
    Stack *stack = (Stack*)malloc(sizeof(Stack));
    stack->elements = (Element*)malloc(10 * sizeof(Element));
    stack->size = 0;
    stack->capacity = 10;
    return stack;
}

void push(Stack *stack, int data) {
    if (stack->size == stack->capacity) {
        stack->capacity *= 2;
        stack->elements = (Element*)realloc(stack->elements, stack->capacity * sizeof(Element));
    }
    stack->elements[stack->size].data = data;
    stack->size++;
}

int pop(Stack *stack) {
    if (stack->size == 0) {
        printf("Stack is empty\n");
        return -1;
    }
    stack->size--;
    return stack->elements[stack->size].data;
}

void destroy_stack(Stack *stack) {
    free(stack->elements);
    free(stack);
}

int main() {
    Stack *stack = create_stack();
    push(stack, 10);
    push(stack, 20);
    push(stack, 30);
    printf("Popped element: %d\n", pop(stack));
    printf("Popped element: %d\n", pop(stack));
    printf("Popped element: %d\n", pop(stack));
    destroy_stack(stack);
    return 0;
}