#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node* array;
    int size;
    int capacity;
} ArrayStack;

ArrayStack* createStack(int capacity) {
    ArrayStack* stack = (ArrayStack*)malloc(sizeof(ArrayStack));
    stack->array = (Node*)malloc(capacity * sizeof(Node));
    stack->size = 0;
    stack->capacity = capacity;
    return stack;
}

void push(ArrayStack* stack, int data) {
    if (stack->size == stack->capacity) {
        stack->capacity *= 2;
        stack->array = (Node*)realloc(stack->array, stack->capacity * sizeof(Node));
    }
    stack->array[stack->size].data = data;
    stack->size++;
}

int pop(ArrayStack* stack) {
    if (stack->size == 0) {
        printf("Stack is empty\n");
        return -1;
    }
    int data = stack->array[stack->size - 1].data;
    stack->size--;
    return data;
}

int isEmpty(ArrayStack* stack) {
    return stack->size == 0;
}

void destroyStack(ArrayStack* stack) {
    free(stack->array);
    free(stack);
}

int main() {
    srand(time(0));
    int capacity = rand() % 10 + 1;
    ArrayStack* stack = createStack(capacity);

    for (int i = 0; i < 20; i++) {
        push(stack, rand() % 100);
    }

    while (!isEmpty(stack)) {
        printf("%d ", pop(stack));
    }

    destroyStack(stack);

    return 0;
}