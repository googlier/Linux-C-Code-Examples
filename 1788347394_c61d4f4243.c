#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct Node {
    int data;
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

void push(Stack* stack, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = stack->top;
    stack->top = newNode;
}

int pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return -1;
    }
    Node* temp = stack->top;
    int data = temp->data;
    stack->top = stack->top->next;
    free(temp);
    return data;
}

void reverseStack(Stack* stack) {
    if (isEmpty(stack)) {
        return;
    }
    int data = pop(stack);
    reverseStack(stack);
    Node* current = stack->top;
    Node* prev = NULL;
    while (current != NULL) {
        Node* next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    stack->top = prev;
    push(stack, data);
}

int main() {
    srand(time(0));
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < MAX; i++) {
        push(&stack, rand() % 100);
    }

    printf("Original stack:\n");
    Stack tempStack;
    initStack(&tempStack);
    while (!isEmpty(&stack)) {
        int data = pop(&stack);
        printf("%d ", data);
        push(&tempStack, data);
    }

    reverseStack(&tempStack);

    printf("\nReversed stack:\n");
    while (!isEmpty(&tempStack)) {
        printf("%d ", pop(&tempStack));
    }

    return 0;
}