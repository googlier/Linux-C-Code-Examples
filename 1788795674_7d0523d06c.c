#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct Stack {
    Node *top;
} Stack;

void initStack(Stack *s) {
    s->top = NULL;
}

int isEmpty(Stack *s) {
    return s->top == NULL;
}

void push(Stack *s, int data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = s->top;
    s->top = newNode;
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return -1;
    }
    Node *temp = s->top;
    int data = temp->data;
    s->top = s->top->next;
    free(temp);
    return data;
}

int peek(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return -1;
    }
    return s->top->data;
}

void freeStack(Stack *s) {
    Node *current = s->top;
    Node *next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    s->top = NULL;
}

int main() {
    srand(time(0));
    Stack s;
    initStack(&s);

    int n = rand() % 10 + 1;

    printf("Pushing %d elements onto the stack\n", n);
    for (int i = 0; i < n; i++) {
        int value = rand() % 100;
        push(&s, value);
        printf("Pushed %d\n", value);
    }

    printf("Popping elements from the stack\n");
    while (!isEmpty(&s)) {
        int value = pop(&s);
        printf("Popped %d\n", value);
    }

    freeStack(&s);
    return 0;
}