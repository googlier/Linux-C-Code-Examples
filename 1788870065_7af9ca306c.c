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
        return -1;
    }
    Node* temp = stack->top;
    int value = temp->data;
    stack->top = stack->top->next;
    free(temp);
    return value;
}

int main() {
    srand(time(NULL));
    Stack stack;
    initStack(&stack);

    int arr[MAX];
    for (int i = 0; i < MAX; i++) {
        arr[i] = rand() % 100;
    }

    for (int i = 0; i < MAX; i++) {
        push(&stack, arr[i]);
    }

    for (int i = 0; i < MAX; i++) {
        printf("%d ", pop(&stack));
    }

    return 0;
}