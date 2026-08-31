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
        return -1; // Error: Stack is empty
    }
    Node* temp = stack->top;
    int data = temp->data;
    stack->top = temp->next;
    free(temp);
    return data;
}

int peek(Stack* stack) {
    if (isEmpty(stack)) {
        return -1; // Error: Stack is empty
    }
    return stack->top->data;
}

int main() {
    srand(time(0));
    Stack stack;
    initStack(&stack);

    int operations = rand() % 10 + 1; // Random number of operations (1-10)
    for (int i = 0; i < operations; i++) {
        if (rand() % 2 == 0) {
            int value = rand() % 100; // Random value to push (0-99)
            push(&stack, value);
            printf("Pushed: %d\n", value);
        } else {
            int value = pop(&stack);
            if (value != -1) {
                printf("Popped: %d\n", value);
            } else {
                printf("Stack is empty\n");
            }
        }
    }

    while (!isEmpty(&stack)) {
        printf("Popped: %d\n", pop(&stack));
    }

    return 0;
}