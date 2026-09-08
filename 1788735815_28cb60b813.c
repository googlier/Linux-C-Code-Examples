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

void push(Stack *s, int data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = s->top;
    s->top = newNode;
}

int pop(Stack *s) {
    if (s->top == NULL) {
        printf("Stack is empty\n");
        return -1;
    }
    Node *temp = s->top;
    int data = temp->data;
    s->top = s->top->next;
    free(temp);
    return data;
}

int isEmpty(Stack *s) {
    return (s->top == NULL);
}

int main() {
    srand(time(NULL));
    Stack s;
    s.top = NULL;

    for (int i = 0; i < 10; i++) {
        push(&s, rand() % 100);
    }

    printf("Stack contents:\n");
    while (!isEmpty(&s)) {
        printf("%d\n", pop(&s));
    }

    return 0;
}