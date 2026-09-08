#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node** nodes;
    int size;
    int capacity;
} Stack;

Stack* createStack(int capacity) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->nodes = (Node**)malloc(capacity * sizeof(Node*));
    stack->size = 0;
    stack->capacity = capacity;
    return stack;
}

int isEmpty(Stack* stack) {
    return stack->size == 0;
}

int isFull(Stack* stack) {
    return stack->size == stack->capacity;
}

void push(Stack* stack, Node* node) {
    if (isFull(stack)) {
        printf("Stack Overflow\n");
        exit(1);
    }
    stack->nodes[stack->size++] = node;
}

Node* pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow\n");
        exit(1);
    }
    return stack->nodes[--stack->size];
}

void destroyStack(Stack* stack) {
    free(stack->nodes);
    free(stack);
}

int main() {
    srand(time(NULL));
    Stack* stack = createStack(10);
    for (int i = 0; i < 10; i++) {
        Node* node = (Node*)malloc(sizeof(Node));
        node->data = rand() % 100;
        push(stack, node);
    }
    while (!isEmpty(stack)) {
        Node* node = pop(stack);
        printf("Popped %d\n", node->data);
        free(node);
    }
    destroyStack(stack);
    return 0;
}