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
        fprintf(stderr, "Stack is empty\n");
        exit(EXIT_FAILURE);
    }
    Node* temp = stack->top;
    int data = temp->data;
    stack->top = stack->top->next;
    free(temp);
    return data;
}

int is_empty(Stack* stack) {
    return stack->top == NULL;
}

int main() {
    srand(time(0));
    Stack stack;
    stack.top = NULL;

    for (int i = 0; i < 10; i++) {
        push(&stack, rand() % 100);
    }

    printf("Stack elements:\n");
    while (!is_empty(&stack)) {
        printf("%d ", pop(&stack));
    }
    printf("\n");

    return 0;
}