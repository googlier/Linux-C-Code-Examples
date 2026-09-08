#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
} Element;

typedef struct {
    Element* elements;
    int size;
    int capacity;
} Stack;

Stack* create_stack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->elements = (Element*)malloc(sizeof(Element) * ARRAY_SIZE);
    stack->size = 0;
    stack->capacity = ARRAY_SIZE;
    return stack;
}

void push(Stack* stack, int value) {
    if (stack->size == stack->capacity) {
        stack->capacity *= 2;
        stack->elements = (Element*)realloc(stack->elements, sizeof(Element) * stack->capacity);
    }
    stack->elements[stack->size].value = value;
    stack->size++;
}

int pop(Stack* stack) {
    if (stack->size == 0) {
        printf("Stack is empty\n");
        return -1;
    }
    stack->size--;
    return stack->elements[stack->size].value;
}

void free_stack(Stack* stack) {
    free(stack->elements);
    free(stack);
}

int main() {
    srand(time(NULL));
    Stack* stack = create_stack();

    for (int i = 0; i < 15; i++) {
        push(stack, rand() % 100);
    }

    printf("Popped elements: ");
    while (stack->size > 0) {
        printf("%d ", pop(stack));
    }
    printf("\n");

    free_stack(stack);
    return 0;
}