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

void push(Stack* s, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = s->top;
    s->top = newNode;
}

int pop(Stack* s) {
    if (s->top == NULL) {
        printf("Stack is empty\n");
        return -1;
    }
    Node* temp = s->top;
    int data = temp->data;
    s->top = temp->next;
    free(temp);
    return data;
}

void printStack(Stack* s) {
    Node* temp = s->top;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Stack s;
    initStack(&s);
    for (int i = 0; i < 10; i++) {
        push(&s, rand() % 100);
    }
    printf("Stack contents: ");
    printStack(&s);
    for (int i = 0; i < 5; i++) {
        printf("Popped: %d\n", pop(&s));
    }
    printf("Final stack contents: ");
    printStack(&s);
    return 0;
}