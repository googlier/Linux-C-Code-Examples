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

void initStack(Stack* s) {
    s->top = NULL;
}

int isEmpty(Stack* s) {
    return s->top == NULL;
}

void push(Stack* s, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = s->top;
    s->top = newNode;
}

int pop(Stack* s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return -1;
    }
    Node* temp = s->top;
    int value = temp->data;
    s->top = temp->next;
    free(temp);
    return value;
}

int peek(Stack* s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return -1;
    }
    return s->top->data;
}

int main() {
    Stack s;
    initStack(&s);

    srand(time(NULL));
    int numOperations = rand() % 10 + 1;

    for (int i = 0; i < numOperations; i++) {
        int operation = rand() % 3;
        if (operation == 0) {
            int value = rand() % 100;
            push(&s, value);
            printf("Push %d\n", value);
        } else if (operation == 1) {
            int value = pop(&s);
            printf("Pop %d\n", value);
        } else {
            int value = peek(&s);
            printf("Peek %d\n", value);
        }
    }

    return 0;
}