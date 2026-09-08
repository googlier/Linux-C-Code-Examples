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
        printf("Stack Overflow\n");
        exit(1);
    }
    s->data[++s->top] = item;
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack Underflow\n");
        exit(1);
    }
    return s->data[s->top--];
}

int peek(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is Empty\n");
        exit(1);
    }
    return s->data[s->top];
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
    srand(time(NULL));
    Stack s;
    initStack(&s);

    for (int i = 0; i < SIZE; i++) {
        push(&s, rand() % 100);
    }

    printf("Original Stack:\n");
    while (!isEmpty(&s)) {
        printf("%d ", pop(&s));
    }
    printf("\n");

    reverseStack(&s);

    printf("Reversed Stack:\n");
    while (!isEmpty(&s)) {
        printf("%d ", pop(&s));
    }
    printf("\n");

    return 0;
}