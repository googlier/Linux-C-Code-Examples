#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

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
        printf("Stack is empty\n");
        return -1;
    }
    Node* temp = stack->top;
    int data = temp->data;
    stack->top = temp->next;
    free(temp);
    return data;
}

void solveProblem() {
    Stack stack;
    initStack(&stack);

    srand(time(0));
    int randomNumbers[MAX];
    for (int i = 0; i < MAX; i++) {
        randomNumbers[i] = rand() % 100;
    }

    for (int i = 0; i < MAX; i++) {
        push(&stack, randomNumbers[i]);
    }

    printf("Random numbers in stack order:\n");
    for (int i = 0; i < MAX; i++) {
        printf("%d\n", pop(&stack));
    }
}

int main() {
    solveProblem();
    return 0;
}