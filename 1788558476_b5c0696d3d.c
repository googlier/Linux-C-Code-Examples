#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct Stack {
    Node *top;
} Stack;

Stack* createStack() {
    Stack *st = (Stack*)malloc(sizeof(Stack));
    st->top = NULL;
    return st;
}

int isEmpty(Stack *st) {
    return (st->top == NULL);
}

void push(Stack *st, int value) {
    Node *temp = (Node*)malloc(sizeof(Node));
    temp->data = value;
    temp->next = st->top;
    st->top = temp;
}

int pop(Stack *st) {
    if(isEmpty(st)) {
        printf("Stack Underflow\n");
        exit(1);
    }
    Node *temp = st->top;
    int value = temp->data;
    st->top = st->top->next;
    free(temp);
    return value;
}

void printStack(Stack *st) {
    if(isEmpty(st)) {
        printf("Stack is Empty\n");
        return;
    }
    Node *temp = st->top;
    printf("Stack elements are: ");
    while(temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    Stack *st = createStack();
    push(st, 10);
    push(st, 20);
    push(st, 30);
    printStack(st);
    pop(st);
    printStack(st);
    return 0;
}