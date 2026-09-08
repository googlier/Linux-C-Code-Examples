#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct node {
    int data;
    struct node* next;
} Node;

typedef struct stack {
    Node* top;
} Stack;

void initStack(Stack* stack) {
    stack->top = NULL;
}

int isEmpty(Stack* stack) {
    return stack->top == NULL;
}

void push(Stack* stack, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = stack->top;
    stack->top = newNode;
}

int pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return -1;
    }
    Node* temp = stack->top;
    int value = temp->data;
    stack->top = temp->next;
    free(temp);
    return value;
}

void display(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return;
    }
    Node* temp = stack->top;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < MAX; i++) {
        push(&stack, rand() % 100);
    }

    printf("Original Stack:\n");
    display(&stack);

    printf("\nPopped elements:\n");
    for (int i = 0; i < MAX / 2; i++) {
        printf("%d\n", pop(&stack));
    }

    printf("\nRemaining Stack:\n");
    display(&stack);

    return 0;
}