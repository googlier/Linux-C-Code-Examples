#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Data;

typedef struct {
    Data* data;
    int size;
    int capacity;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->data = (Data*)malloc(sizeof(Data) * 10);
    stack->size = 0;
    stack->capacity = 10;
    return stack;
}

void push(Stack* stack, int value) {
    if (stack->size == stack->capacity) {
        stack->capacity *= 2;
        stack->data = (Data*)realloc(stack->data, sizeof(Data) * stack->capacity);
    }
    stack->data[stack->size].value = value;
    stack->size++;
}

int pop(Stack* stack) {
    if (stack->size == 0) {
        fprintf(stderr, "Stack is empty\n");
        return -1;
    }
    stack->size--;
    return stack->data[stack->size].value;
}

void deleteStack(Stack* stack) {
    free(stack->data);
    free(stack);
}

int main() {
    Stack* stack = createStack();
    push(stack, 10);
    push(stack, 20);
    push(stack, 30);
    printf("%d\n", pop(stack));
    printf("%d\n", pop(stack));
    printf("%d\n", pop(stack));
    deleteStack(stack);
    return 0;
}