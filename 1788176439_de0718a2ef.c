#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node** elements;
    int size;
    int capacity;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->elements = (Node**)malloc(10 * sizeof(Node*));
    stack->size = 0;
    stack->capacity = 10;
    return stack;
}

void push(Stack* stack, Node* node) {
    if (stack->size >= stack->capacity) {
        stack->capacity *= 2;
        stack->elements = (Node**)realloc(stack->elements, stack->capacity * sizeof(Node*));
    }
    stack->elements[stack->size++] = node;
}

Node* pop(Stack* stack) {
    if (stack->size == 0) {
        return NULL;
    }
    Node* node = stack->elements[--stack->size];
    if (stack->size <= stack->capacity / 4) {
        stack->capacity /= 2;
        stack->elements = (Node**)realloc(stack->elements, stack->capacity * sizeof(Node*));
    }
    return node;
}

void freeStack(Stack* stack) {
    for (int i = 0; i < stack->size; i++) {
        free(stack->elements[i]);
    }
    free(stack->elements);
    free(stack);
}

int main() {
    srand(time(NULL));
    Stack* stack = createStack();
    for (int i = 0; i < 20; i++) {
        Node* node = (Node*)malloc(sizeof(Node));
        node->data = rand() % 100;
        push(stack, node);
    }
    while (stack->size > 0) {
        Node* node = pop(stack);
        printf("%d ", node->data);
        free(node);
    }
    freeStack(stack);
    return 0;
}