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

void push(Stack* stack, int item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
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

int peek(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return -1;
    }
    return stack->top->data;
}

int main() {
    srand(time(0));
    Stack* stack = createStack();
    int operations = rand() % 10 + 1;

    for (int i = 0; i < operations; i++) {
        int choice = rand() % 4;
        switch (choice) {
            case 0:
                push(stack, rand() % 100);
                break;
            case 1:
                pop(stack);
                break;
            case 2:
                printf("Top element: %d\n", peek(stack));
                break;
            case 3:
                printf("Stack is empty: %s\n", isEmpty(stack) ? "true" : "false");
                break;
        }
    }

    while (!isEmpty(stack)) {
        pop(stack);
    }

    free(stack);
    return 0;
}