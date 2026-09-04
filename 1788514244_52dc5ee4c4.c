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

Stack* createStack(int capacity) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->elements = (Node**)malloc(capacity * sizeof(Node*));
    stack->size = 0;
    stack->capacity = capacity;
    return stack;
}

void push(Stack* stack, Node* node) {
    if (stack->size == stack->capacity) {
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
    return node;
}

int is_empty(Stack* stack) {
    return stack->size == 0;
}

void destroyStack(Stack* stack) {
    free(stack->elements);
    free(stack);
}

Node* createNode(int data) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->data = data;
    return node;
}

void printNode(Node* node) {
    printf("%d ", node->data);
}

void printStack(Stack* stack) {
    for (int i = stack->size - 1; i >= 0; i--) {
        printNode(stack->elements[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Stack* stack = createStack(2);
    for (int i = 0; i < 5; i++) {
        Node* node = createNode(rand() % 100);
        push(stack, node);
    }
    printf("Stack: ");
    printStack(stack);
    while (!is_empty(stack)) {
        Node* node = pop(stack);
        printNode(node);
        free(node);
    }
    destroyStack(stack);
    return 0;
}