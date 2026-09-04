#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 100

typedef struct {
    int data;
} Node;

typedef struct {
    Node* array[SIZE];
    int top;
} Stack;

void initStack(Stack* stack) {
    stack->top = -1;
}

int isEmpty(Stack* stack) {
    return stack->top == -1;
}

void push(Stack* stack, Node* node) {
    if (stack->top == SIZE - 1) {
        printf("Stack Overflow\n");
        exit(1);
    }
    stack->array[++stack->top] = node;
}

Node* pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow\n");
        exit(1);
    }
    return stack->array[stack->top--];
}

Node* peek(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        exit(1);
    }
    return stack->array[stack->top];
}

void destroyNode(Node* node) {
    free(node);
}

void destroyStack(Stack* stack) {
    while (!isEmpty(stack)) {
        Node* node = pop(stack);
        destroyNode(node);
    }
}

int main() {
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < 10; i++) {
        Node* node = (Node*)malloc(sizeof(Node));
        node->data = i;
        push(&stack, node);
    }

    while (!isEmpty(&stack)) {
        Node* node = pop(&stack);
        printf("Popped: %d\n", node->data);
        destroyNode(node);
    }

    destroyStack(&stack);

    return 0;
}