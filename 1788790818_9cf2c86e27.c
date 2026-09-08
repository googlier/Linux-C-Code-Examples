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

void push(Stack* stack, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = stack->top;
    stack->top = newNode;
}

int pop(Stack* stack) {
    if (stack->top == NULL) {
        printf("Stack is empty\n");
        return -1;
    }
    Node* temp = stack->top;
    int poppedValue = temp->data;
    stack->top = stack->top->next;
    free(temp);
    return poppedValue;
}

void displayStack(Stack* stack) {
    Node* current = stack->top;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->top = NULL;

    for (int i = 0; i < 10; i++) {
        push(stack, rand() % 100);
    }

    printf("Stack Contents:\n");
    displayStack(stack);

    printf("Popped Values:\n");
    for (int i = 0; i < 10; i++) {
        int popped = pop(stack);
        printf("%d\n", popped);
    }

    return 0;
}