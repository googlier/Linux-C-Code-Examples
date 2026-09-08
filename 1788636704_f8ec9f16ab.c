#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes[MAX];
    int count;
} Stack;

void initStack(Stack* stack) {
    stack->count = 0;
}

int isEmpty(Stack* stack) {
    return stack->count == 0;
}

void push(Stack* stack, Node* node) {
    if (stack->count < MAX) {
        stack->nodes[stack->count++] = node;
    }
}

Node* pop(Stack* stack) {
    if (!isEmpty(stack)) {
        return stack->nodes[--stack->count];
    }
    return NULL;
}

Node* peek(Stack* stack) {
    if (!isEmpty(stack)) {
        return stack->nodes[stack->count - 1];
    }
    return NULL;
}

void freeNode(Node* node) {
    free(node);
}

int main() {
    srand(time(NULL));
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < 10; i++) {
        Node* node = (Node*)malloc(sizeof(Node));
        node->value = rand() % 100;
        push(&stack, node);
    }

    while (!isEmpty(&stack)) {
        Node* node = pop(&stack);
        printf("Popped value: %d\n", node->value);
        freeNode(node);
    }

    return 0;
}