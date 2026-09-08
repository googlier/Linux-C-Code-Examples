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

void display(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
    } else {
        printf("Stack elements:\n");
        for (int i = s->top; i >= 0; i--) {
            printf("%d\n", s->data[i]);
        }
    }
}

int main() {
    srand(time(0));
    Stack s;
    initStack(&s);

    for (int i = 0; i < SIZE; i++) {
        push(&s, rand() % 100);
    }

    printf("Original Stack:\n");
    display(&s);

    int popped = pop(&s);
    printf("Popped element: %d\n", popped);

    printf("Stack after popping:\n");
    display(&s);

    return 0;
}