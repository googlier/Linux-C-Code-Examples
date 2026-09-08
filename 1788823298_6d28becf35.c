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
        fprintf(stderr, "Stack is empty\n");
        exit(1);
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
    initStack(&stack);

    for (int i = 0; i < 10; i++) {
        int randomNum = rand() % 100;
        push(&stack, randomNum);
        printf("Pushed %d\n", randomNum);
    }

    while (!isEmpty(&stack)) {
        int popped = pop(&stack);
        printf("Popped %d\n", popped);
    }

    return 0;
}