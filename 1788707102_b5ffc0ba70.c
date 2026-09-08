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

void push(Stack* stack, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = stack->top;
    stack->top = newNode;
}

int pop(Stack* stack) {
    if (stack->top == NULL) {
        return -1;
    }
    Node* temp = stack->top;
    int data = temp->data;
    stack->top = stack->top->next;
    free(temp);
    return data;
}

void display(Stack* stack) {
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
    initStack(&stack);

    int size = rand() % 10 + 1;
    printf("Stack size: %d\n", size);

    for (int i = 0; i < size; i++) {
        int value = rand() % 100;
        push(&stack, value);
    }

    printf("Stack after pushing elements: ");
    display(&stack);

    printf("Popped element: %d\n", pop(&stack));

    printf("Stack after popping one element: ");
    display(&stack);

    return 0;
}