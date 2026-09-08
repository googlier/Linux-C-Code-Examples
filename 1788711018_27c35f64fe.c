#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000

typedef struct {
    int value;
} Node;

typedef struct {
    Node *nodes;
    int size;
} Stack;

Stack* createStack(int capacity) {
    Stack *stack = (Stack*) malloc(sizeof(Stack));
    stack->nodes = (Node*) malloc(capacity * sizeof(Node));
    stack->size = 0;
    return stack;
}

int isEmpty(Stack *stack) {
    return stack->size == 0;
}

int isFull(Stack *stack, int capacity) {
    return stack->size == capacity;
}

void push(Stack *stack, Node node, int capacity) {
    if (isFull(stack, capacity)) {
        printf("Stack Overflow\n");
        return;
    }
    stack->nodes[stack->size++] = node;
}

Node pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow\n");
        Node emptyNode = {0};
        return emptyNode;
    }
    return stack->nodes[--stack->size];
}

int main() {
    srand(time(NULL));
    int capacity = ARRAY_SIZE;
    Stack *stack = createStack(capacity);

    for (int i = 0; i < capacity; i++) {
        Node node = {rand() % 100};
        push(stack, node, capacity);
    }

    while (!isEmpty(stack)) {
        Node node = pop(stack);
        printf("Popped: %d\n", node.value);
    }

    free(stack->nodes);
    free(stack);

    return 0;
}