#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes[MAX];
    int size;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->size = 0;
    return stack;
}

int isEmpty(Stack* stack) {
    return stack->size == 0;
}

int isFull(Stack* stack) {
    return stack->size == MAX;
}

void push(Stack* stack, Node* node) {
    if (isFull(stack)) {
        printf("Stack Overflow\n");
        return;
    }
    stack->nodes[stack->size++] = node;
}

Node* pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow\n");
        return NULL;
    }
    return stack->nodes[--stack->size];
}

Node* peek(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is Empty\n");
        return NULL;
    }
    return stack->nodes[stack->size - 1];
}

int main() {
    srand(time(0));
    Stack* stack = createStack();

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

    free(stack);
    return 0;
}