#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} Stack;

void initStack(Stack* stack) {
    stack->head = NULL;
}

int isEmpty(Stack* stack) {
    return stack->head == NULL;
}

void push(Stack* stack, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = stack->head;
    stack->head = newNode;
}

int pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return -1;
    }
    Node* temp = stack->head;
    int data = temp->data;
    stack->head = temp->next;
    free(temp);
    return data;
}

int top(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return -1;
    }
    return stack->head->data;
}

void printStack(Stack* stack) {
    Node* temp = stack->head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < SIZE; i++) {
        push(&stack, rand() % 100);
    }

    printf("Stack elements: ");
    printStack(&stack);

    printf("Top element: %d\n", top(&stack));

    printf("Popped elements: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", pop(&stack));
    }
    printf("\n");

    return 0;
}