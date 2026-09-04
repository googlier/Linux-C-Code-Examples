#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int data;
    struct node *next;
} Node;

typedef struct stack {
    Node *top;
} Stack;

void init_stack(Stack *s) {
    s->top = NULL;
}

int is_empty(Stack *s) {
    return s->top == NULL;
}

void push(Stack *s, int data) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = s->top;
    s->top = new_node;
}

int pop(Stack *s) {
    if (is_empty(s)) {
        return -1;
    }
    Node *temp = s->top;
    int data = temp->data;
    s->top = s->top->next;
    free(temp);
    return data;
}

int peek(Stack *s) {
    if (is_empty(s)) {
        return -1;
    }
    return s->top->data;
}

int main() {
    Stack s;
    init_stack(&s);
    push(&s, 10);
    push(&s, 20);
    push(&s, 30);
    printf("Top element: %d\n", peek(&s));
    printf("Popped element: %d\n", pop(&s));
    printf("Top element after pop: %d\n", peek(&s));
    return 0;
}