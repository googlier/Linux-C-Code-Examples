#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node** nodes;
    int size;
    int capacity;
} ArrayStack;

ArrayStack* create_stack(int capacity) {
    ArrayStack* stack = (ArrayStack*)malloc(sizeof(ArrayStack));
    stack->nodes = (Node**)malloc(capacity * sizeof(Node*));
    stack->size = 0;
    stack->capacity = capacity;
    return stack;
}

void push(ArrayStack* stack, Node* node) {
    if (stack->size == stack->capacity) {
        stack->capacity *= 2;
        stack->nodes = (Node**)realloc(stack->nodes, stack->capacity * sizeof(Node*));
    }
    stack->nodes[stack->size++] = node;
}

Node* pop(ArrayStack* stack) {
    if (stack->size == 0) return NULL;
    Node* node = stack->nodes[--stack->size];
    return node;
}

int main() {
    ArrayStack* stack = create_stack(2);
    Node* node1 = (Node*)malloc(sizeof(Node));
    node1->data = 1;
    Node* node2 = (Node*)malloc(sizeof(Node));
    node2->data = 2;
    push(stack, node1);
    push(stack, node2);
    Node* node = pop(stack);
    printf("%d\n", node->data);
    free(node);
    node = pop(stack);
    printf("%d\n", node->data);
    free(node);
    free(stack->nodes);
    free(stack);
    return 0;
}