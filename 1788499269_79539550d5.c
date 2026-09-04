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

void push(Stack* stack, char* data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->data, data);
    newNode->next = stack->top;
    stack->top = newNode;
}

char* pop(Stack* stack) {
    if (isEmpty(stack)) {
        return NULL;
    }
    Node* temp = stack->top;
    char* data = (char*)malloc(MAX_STR_LEN * sizeof(char));
    strcpy(data, temp->data);
    stack->top = temp->next;
    free(temp);
    return data;
}

int main() {
    Stack stack;
    initStack(&stack);

    push(&stack, "Hello");
    push(&stack, "World");

    printf("%s ", pop(&stack));
    printf("%s ", pop(&stack));

    return 0;
}