#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} Stack;

void initStack(Stack *s) {
    s->size = 0;
}

int isEmpty(Stack *s) {
    return s->size == 0;
}

void push(Stack *s, int value) {
    if (s->size < MAX) {
        s->data[s->size++] = value;
    } else {
        printf("Stack overflow\n");
    }
}

int pop(Stack *s) {
    if (!isEmpty(s)) {
        return s->data[--s->size];
    } else {
        printf("Stack underflow\n");
        return -1;
    }
}

int peek(Stack *s) {
    if (!isEmpty(s)) {
        return s->data[s->size - 1];
    } else {
        printf("Stack is empty\n");
        return -1;
    }
}

int main() {
    Stack s;
    initStack(&s);

    push(&s, 10);
    push(&s, 20);
    push(&s, 30);

    printf("Top element: %d\n", peek(&s));

    printf("Popped element: %d\n", pop(&s));
    printf("Popped element: %d\n", pop(&s));

    printf("Top element: %d\n", peek(&s));

    return 0;
}