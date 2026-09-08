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

void display(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is Empty\n");
    } else {
        printf("Stack elements are: ");
        for (int i = s->top; i >= 0; i--) {
            printf("%d ", s->data[i]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));
    Stack s;
    initStack(&s);

    for (int i = 0; i < SIZE; i++) {
        push(&s, rand() % 100);
    }

    display(&s);

    while (!isEmpty(&s)) {
        printf("Popped: %d\n", pop(&s));
    }

    return 0;
}