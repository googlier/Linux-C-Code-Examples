#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct Stack {
    Node* top;
} Stack;

void push(Stack* stack, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = stack->top;
    stack->top = newNode;
}

int pop(Stack* stack) {
    if (stack->top == NULL) {
        printf("Stack is empty\n");
        return -1;
    }
    Node* temp = stack->top;
    int data = temp->data;
    stack->top = temp->next;
    free(temp);
    return data;
}

int main() {
    srand(time(NULL));
    Stack stack;
    stack.top = NULL;

    for (int i = 0; i < MAX_SIZE; i++) {
        push(&stack, rand() % 100);
    }

    printf("Popped elements: ");
    while (stack.top != NULL) {
        printf("%d ", pop(&stack));
    }

    return 0;
}