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

void push(Stack* stack, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = stack->top;
    stack->top = newNode;
}

int pop(Stack* stack) {
    if (stack->top == NULL) {
        return -1; // Error: stack is empty
    }
    Node* temp = stack->top;
    int data = temp->data;
    stack->top = temp->next;
    free(temp);
    return data;
}

void printStack(Stack* stack) {
    Node* current = stack->top;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Stack stack;
    stack.top = NULL;

    for (int i = 0; i < 10; i++) {
        push(&stack, rand() % 100);
    }

    printf("Stack after pushing elements:\n");
    printStack(&stack);

    for (int i = 0; i < 5; i++) {
        int popped = pop(&stack);
        printf("Popped element: %d\n", popped);
    }

    printf("Stack after popping elements:\n");
    printStack(&stack);

    return 0;
}