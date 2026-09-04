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
    } else {
        s->data[++s->top] = item;
    }
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack Underflow\n");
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
    Stack stack;
    initStack(&stack);

    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        int num = rand() % 100;
        push(&stack, num);
        printf("Pushed %d onto stack\n", num);
    }

    printf("Popped %d from stack\n", pop(&stack));
    printf("Top of stack is %d\n", peek(&stack));

    return 0;
}