#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Stack;

void initStack(Stack *s) {
    s->size = 0;
}

int isEmpty(Stack *s) {
    return s->size == 0;
}

int isFull(Stack *s) {
    return s->size == MAX_SIZE;
}

void push(Stack *s, int value) {
    if (!isFull(s)) {
        s->data[s->size++] = value;
    }
}

int pop(Stack *s) {
    if (!isEmpty(s)) {
        return s->data[--s->size];
    }
    return -1;
}

int peek(Stack *s) {
    if (!isEmpty(s)) {
        return s->data[s->size - 1];
    }
    return -1;
}

int main() {
    Stack stack;
    initStack(&stack);

    push(&stack, 10);
    push(&stack, 20);
    push(&stack, 30);

    printf("Top element: %d\n", peek(&stack));
    printf("Popped element: %d\n", pop(&stack));
    printf("Top element: %d\n", peek(&stack));

    return 0;
}