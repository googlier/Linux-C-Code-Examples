#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

void push(Stack *s, int item) {
    if (isFull(s)) {
        printf("Stack overflow\n");
    } else {
        s->data[++s->top] = item;
    }
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack underflow\n");
        return -1;
    } else {
        return s->data[s->top--];
    }
}

int peek(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return -1;
    } else {
        return s->data[s->top];
    }
}

int main() {
    srand(time(0));
    Stack s;
    initStack(&s);

    for (int i = 0; i < 15; i++) {
        push(&s, rand() % 100);
    }

    printf("Top element: %d\n", peek(&s));

    while (!isEmpty(&s)) {
        printf("%d ", pop(&s));
    }

    return 0;
}