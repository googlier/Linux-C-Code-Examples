#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a simple interface for a stack
typedef struct Stack {
    int size;
    int capacity;
    int* elements;
} Stack;

// Create a new stack
Stack* createStack(int capacity) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->size = 0;
    stack->capacity = capacity;
    stack->elements = (int*)malloc(capacity * sizeof(int));
    return stack;
}

// Check if the stack is empty
int isEmpty(Stack* stack) {
    return stack->size == 0;
}

// Push an element onto the stack
void push(Stack* stack, int item) {
    if (stack->size >= stack->capacity) {
        stack->capacity *= 2;
        stack->elements = (int*)realloc(stack->elements, stack->capacity * sizeof(int));
    }
    stack->elements[stack->size++] = item;
}

// Pop an element from the stack
int pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return -1;
    }
    return stack->elements[--stack->size];
}

// Define a function to reverse a string using a stack
void reverseString(char* str) {
    int length = strlen(str);
    Stack* stack = createStack(length);
    for (int i = 0; i < length; i++) {
        push(stack, str[i]);
    }
    for (int i = 0; i < length; i++) {
        str[i] = pop(stack);
    }
    free(stack->elements);
    free(stack);
}

int main() {
    char str[] = "Hello, World!";
    printf("Original string: %s\n", str);
    reverseString(str);
    printf("Reversed string: %s\n", str);
    return 0;
}