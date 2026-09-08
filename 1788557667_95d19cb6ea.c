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
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->nodes = (Node**)malloc(10 * sizeof(Node*));
    stack->size = 0;
    stack->capacity = 10;
    return stack;
}

void push(Stack* stack, Node* node) {
    if (stack->size == stack->capacity) {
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

void freeStack(Stack* stack) {
    for (int i = 0; i < stack->size; i++) {
        free(stack->nodes[i]);
    }
    free(stack->nodes);
    free(stack);
}

int main() {
    Stack* stack = createStack();

    Node* node1 = (Node*)malloc(sizeof(Node));
    node1->data = 10;
    push(stack, node1);

    Node* node2 = (Node*)malloc(sizeof(Node));
    node2->data = 20;
    push(stack, node2);

    Node* poppedNode = pop(stack);
    if (poppedNode != NULL) {
        printf("Popped Node Data: %d\n", poppedNode->data);
        free(poppedNode);
    }

    poppedNode = pop(stack);
    if (poppedNode != NULL) {
        printf("Popped Node Data: %d\n", poppedNode->data);
        free(poppedNode);
    }

    freeStack(stack);

    return 0;
}