#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int size;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->nodes = (Node*)malloc(MAX * sizeof(Node));
    stack->size = 0;
    return stack;
}

void push(Stack* stack, Node node) {
    stack->nodes[stack->size++] = node;
}

Node pop(Stack* stack) {
    return stack->nodes[--stack->size];
}

int isEmpty(Stack* stack) {
    return stack->size == 0;
}

int main() {
    srand(time(0));
    Stack* stack = createStack();
    Node node;

    for (int i = 0; i < 10; i++) {
        node.value = rand() % 100;
        push(stack, node);
    }

    while (!isEmpty(stack)) {
        node = pop(stack);
        printf("%d ", node.value);
    }

    free(stack->nodes);
    free(stack);

    return 0;
}