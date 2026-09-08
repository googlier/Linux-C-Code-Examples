#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Data;

typedef struct {
    Data* data;
    int size;
    int capacity;
} Stack;

void initializeStack(Stack* stack, int capacity) {
    stack->data = (Data*)malloc(capacity * sizeof(Data));
    stack->size = 0;
    stack->capacity = capacity;
}

void push(Stack* stack, Data value) {
    if (stack->size >= stack->capacity) {
        stack->capacity *= 2;
        stack->data = (Data*)realloc(stack->data, stack->capacity * sizeof(Data));
    }
    stack->data[stack->size++] = value;
}

Data pop(Stack* stack) {
    if (stack->size == 0) {
        fprintf(stderr, "Stack is empty\n");
        exit(1);
    }
    return stack->data[--stack->size];
}

int isEmpty(Stack* stack) {
    return stack->size == 0;
}

int main() {
    srand(time(NULL));
    Stack stack;
    initializeStack(&stack, 1);

    for (int i = 0; i < 10; i++) {
        Data data = {rand() % 100};
        push(&stack, data);
    }

    while (!isEmpty(&stack)) {
        Data data = pop(&stack);
        printf("%d ", data.value);
    }

    free(stack.data);
    return 0;
}