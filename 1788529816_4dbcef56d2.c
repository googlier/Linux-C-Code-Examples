#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct Node {
    char data[MAX_LEN];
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

void pop(Stack* stack) {
    if (!isEmpty(stack)) {
        Node* temp = stack->top;
        stack->top = stack->top->next;
        free(temp);
    }
}

void printStack(Stack* stack) {
    Node* temp = stack->top;
    while (temp != NULL) {
        printf("%s\n", temp->data);
        temp = temp->next;
    }
}

int main() {
    srand(time(NULL));
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < 10; i++) {
        char data[MAX_LEN];
        sprintf(data, "Item%d", rand() % 100);
        push(&stack, data);
    }

    printStack(&stack);

    while (!isEmpty(&stack)) {
        pop(&stack);
    }

    return 0;
}