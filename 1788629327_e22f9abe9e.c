#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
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
    int popped = temp->data;
    stack->top = temp->next;
    free(temp);
    return popped;
}

void reverseStack(Stack* stack) {
    if (isEmpty(stack)) {
        return;
    }
    int data = pop(stack);
    reverseStack(stack);
    insertAtBottom(stack, data);
}

void insertAtBottom(Stack* stack, int data) {
    if (isEmpty(stack)) {
        push(stack, data);
        return;
    }
    int temp = pop(stack);
    insertAtBottom(stack, data);
    push(stack, temp);
}

int main() {
    srand(time(0));
    Stack* stack = createStack();
    for (int i = 0; i < 10; i++) {
        push(stack, rand() % 100);
    }
    printf("Original stack: ");
    while (!isEmpty(stack)) {
        printf("%d ", pop(stack));
    }
    printf("\n");
    reverseStack(stack);
    printf("Reversed stack: ");
    while (!isEmpty(stack)) {
        printf("%d ", pop(stack));
    }
    printf("\n");
    return 0;
}