#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node** elements;
    int size;
    int capacity;
} ArrayStack;

void initStack(ArrayStack* stack, int initialCapacity) {
    stack->elements = (Node**)malloc(initialCapacity * sizeof(Node*));
    stack->size = 0;
    stack->capacity = initialCapacity;
}

void push(ArrayStack* stack, Node* node) {
    if (stack->size == stack->capacity) {
        stack->capacity *= 2;
        stack->elements = (Node**)realloc(stack->elements, stack->capacity * sizeof(Node*));
    }
    stack->elements[stack->size++] = node;
}

Node* pop(ArrayStack* stack) {
    if (stack->size == 0) {
        return NULL;
    }
    return stack->elements[--stack->size];
}

int isEmpty(ArrayStack* stack) {
    return stack->size == 0;
}

void freeStack(ArrayStack* stack) {
    free(stack->elements);
    stack->elements = NULL;
    stack->size = 0;
    stack->capacity = 0;
}

int main() {
    srand(time(NULL));
    ArrayStack stack;
    initStack(&stack, 10);

    for (int i = 0; i < 20; i++) {
        Node* node = (Node*)malloc(sizeof(Node));
        node->value = rand() % 100;
        push(&stack, node);
    }

    while (!isEmpty(&stack)) {
        Node* node = pop(&stack);
        printf("%d ", node->value);
        free(node);
    }

    freeStack(&stack);
    return 0;
}