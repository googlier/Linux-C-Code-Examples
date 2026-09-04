#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

void push(Stack* stack, int item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
    newNode->next = stack->head;
    stack->head = newNode;
}

int pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return -1;
    }
    Node* temp = stack->head;
    int popped = temp->data;
    stack->head = temp->next;
    free(temp);
    return popped;
}

int peek(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return -1;
    }
    return stack->head->data;
}

void printStack(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
        return;
    }
    Node* temp = stack->head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    Stack stack;
    initStack(&stack);

    srand(time(0));
    int randomNumbers[SIZE];
    for (int i = 0; i < SIZE; i++) {
        randomNumbers[i] = rand() % 100;
        push(&stack, randomNumbers[i]);
    }

    printf("Original Stack: ");
    printStack(&stack);

    printf("Popped Elements: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", pop(&stack));
    }
    printf("\n");

    printf("Final Stack: ");
    printStack(&stack);

    return 0;
}