#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int size;
} Stack;

void push(Stack* stack, Node* node) {
    stack->nodes = realloc(stack->nodes, (stack->size + 1) * sizeof(Node));
    stack->nodes[stack->size++] = *node;
}

Node* pop(Stack* stack) {
    if (stack->size == 0) return NULL;
    Node* node = &stack->nodes[stack->size - 1];
    stack->size--;
    stack->nodes = realloc(stack->nodes, stack->size * sizeof(Node));
    return node;
}

int main() {
    srand(time(NULL));
    Stack stack;
    stack.nodes = NULL;
    stack.size = 0;

    for (int i = 0; i < 10; i++) {
        Node node;
        node.data = rand() % 100;
        push(&stack, &node);
    }

    printf("Popped elements: ");
    while (Node* node = pop(&stack)) {
        printf("%d ", node->data);
    }
    printf("\n");

    free(stack.nodes);
    return 0;
}