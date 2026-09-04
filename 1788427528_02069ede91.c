#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int top;
} Stack;

void initStack(Stack *s) {
    s->top = -1;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

int isFull(Stack *s) {
    return s->top == MAX_SIZE - 1;
}

void push(Stack *s, int value) {
    if (isFull(s)) {
        printf("Stack overflow\n");
        exit(1);
    }
    s->data[++s->top] = value;
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack underflow\n");
        exit(1);
    }
    return s->data[s->top--];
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
    Stack myStack;
    initStack(&myStack);

    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        push(&myStack, rand() % 100);
    }

    printf("Original stack:\n");
    while (!isEmpty(&myStack)) {
        printf("%d ", pop(&myStack));
    }
    printf("\n");

    reverseStack(&myStack);

    printf("Reversed stack:\n");
    while (!isEmpty(&myStack)) {
        printf("%d ", pop(&myStack));
    }
    printf("\n");

    return 0;
}