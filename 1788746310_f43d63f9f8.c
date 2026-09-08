#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct Node {
    char data[MAX_LENGTH];
    struct Node* next;
} Node;

typedef struct Stack {
    Node* top;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->top = NULL;
    return stack;
}

int isEmpty(Stack* stack) {
    return stack->top == NULL;
}

void push(Stack* stack, char* data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->data, data);
    newNode->next = stack->top;
    stack->top = newNode;
}

void pop(Stack* stack, char* buffer) {
    if (isEmpty(stack)) {
        strcpy(buffer, "Stack is empty");
    } else {
        Node* temp = stack->top;
        strcpy(buffer, temp->data);
        stack->top = temp->next;
        free(temp);
    }
}

int main() {
    Stack* stack = createStack();
    char buffer[MAX_LENGTH];

    push(stack, "Hello");
    push(stack, "World");
    push(stack, "!");

    pop(stack, buffer);
    printf("%s\n", buffer);

    pop(stack, buffer);
    printf("%s\n", buffer);

    pop(stack, buffer);
    printf("%s\n", buffer);

    pop(stack, buffer);
    printf("%s\n", buffer);

    return 0;
}