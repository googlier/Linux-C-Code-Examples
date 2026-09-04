#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int top;
} Stack;

void initStack(Stack *s) {
    s->top = -1;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

int isFull(Stack *s) {
    return s->top == SIZE - 1;
}

void push(Stack *s, int value) {
    if (!isFull(s)) {
        s->data[++s->top] = value;
    }
}

int pop(Stack *s) {
    if (!isEmpty(s)) {
        return s->data[s->top--];
    }
    return -1;
}

int peek(Stack *s) {
    if (!isEmpty(s)) {
        return s->data[s->top];
    }
    return -1;
}

void reverseStack(Stack *s) {
    Stack temp;
    initStack(&temp);

    while (!isEmpty(s)) {
        push(&temp, pop(s));
    }

    while (!isEmpty(&temp)) {
        push(s, pop(&temp));
    }
}

int main() {
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < 5; i++) {
        push(&stack, i);
    }

    reverseStack(&stack);

    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }

    return 0;
}