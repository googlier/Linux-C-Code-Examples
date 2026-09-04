#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data;
} Node;

typedef struct {
    Node** nodes;
    int size;
    int capacity;
} Stack;

Stack* create_stack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->nodes = (Node**)malloc(ARRAY_SIZE * sizeof(Node*));
    stack->size = 0;
    stack->capacity = ARRAY_SIZE;
    return stack;
}

void push(Stack* stack, Node* node) {
    if (stack->size >= stack->capacity) {
        stack->capacity *= 2;
        stack->nodes = (Node**)realloc(stack->nodes, stack->capacity * sizeof(Node*));
    }
    stack->nodes[stack->size++] = node;
}

Node* pop(Stack* stack) {
    if (stack->size == 0) {
        return NULL;
    }
    return stack->nodes[--stack->size];
}

int is_empty(Stack* stack) {
    return stack->size == 0;
}

void free_stack(Stack* stack) {
    for (int i = 0; i < stack->size; i++) {
        free(stack->nodes[i]);
    }
    free(stack->nodes);
    free(stack);
}

int main() {
    srand(time(NULL));

    Stack* stack = create_stack();

    for (int i = 0; i < 10; i++) {
        Node* node = (Node*)malloc(sizeof(Node));
        node->data = rand() % 100;
        push(stack, node);
    }

    while (!is_empty(stack)) {
        Node* node = pop(stack);
        printf("Popped value: %d\n", node->data);
        free(node);
    }

    free_stack(stack);

    return 0;
}