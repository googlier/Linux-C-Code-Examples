#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

typedef struct Node {
    char data[MAX_STR_LEN];
    struct Node* next;
} Node;

typedef struct Stack {
    Node* top;
} Stack;

void initStack(Stack* stack) {
    stack->top = NULL;
}

int isEmpty(Stack* stack) {
    return stack->top == NULL;
}

void push(Stack* stack, const char* data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->data, data);
    newNode->next = stack->top;
    stack->top = newNode;
}

void pop(Stack* stack) {
    if (!isEmpty(stack)) {
        Node* temp = stack->top;
        stack->top = stack->top->next;
        free(temp);
    }
}

void printStack(Stack* stack) {
    Node* current = stack->top;
    while (current != NULL) {
        printf("%s\n", current->data);
        current = current->next;
    }
}

int main() {
    Stack stack;
    initStack(&stack);

    push(&stack, "hello");
    push(&stack, "world");
    push(&stack, "C Programming");

    printf("Stack contents:\n");
    printStack(&stack);

    pop(&stack);
    printf("After popping:\n");
    printStack(&stack);

    return 0;
}