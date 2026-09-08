#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int size;
    int capacity;
} Stack;

Stack* createStack(int capacity) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->nodes = (Node*)malloc(capacity * sizeof(Node));
    stack->size = 0;
    stack->capacity = capacity;
    return stack;
}

int isEmpty(Stack* stack) {
    return stack->size == 0;
}

void push(Stack* stack, int data) {
    if (stack->size == stack->capacity) {
        stack->capacity *= 2;
        stack->nodes = (Node*)realloc(stack->nodes, stack->capacity * sizeof(Node));
    }
    stack->nodes[stack->size].data = data;
    stack->size++;
}

int pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return -1;
    }
    int data = stack->nodes[stack->size - 1].data;
    stack->size--;
    return data;
}

void destroyStack(Stack* stack) {
    free(stack->nodes);
    free(stack);
}

int main() {
    srand(time(0));
    int capacity = rand() % 10 + 1;
    Stack* stack = createStack(capacity);
    int i;

    for (i = 0; i < capacity; i++) {
        int data = rand() % 100;
        push(stack, data);
    }

    printf("Popped elements: ");
    for (i = 0; i < capacity; i++) {
        printf("%d ", pop(stack));
    }
    printf("\n");

    destroyStack(stack);
    return 0;
}