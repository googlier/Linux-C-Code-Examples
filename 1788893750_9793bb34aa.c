#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int top;
} Stack;

void initStack(Stack *s) {
    s->top = -1;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

int isFull(Stack *s) {
    return s->top == MAX - 1;
}

void push(Stack *s, int value) {
    if (!isFull(s)) {
        s->data[++s->top] = value;
    } else {
        printf("Stack Overflow\n");
    }
}

int pop(Stack *s) {
    if (!isEmpty(s)) {
        return s->data[s->top--];
    } else {
        printf("Stack Underflow\n");
        return -1;
    }
}

void display(Stack *s) {
    if (!isEmpty(s)) {
        printf("Stack: ");
        for (int i = s->top; i >= 0; i--) {
            printf("%d ", s->data[i]);
        }
        printf("\n");
    } else {
        printf("Stack is empty\n");
    }
}

int main() {
    srand(time(0));
    Stack s;
    initStack(&s);

    for (int i = 0; i < 10; i++) {
        push(&s, rand() % 100);
    }

    display(&s);

    while (!isEmpty(&s)) {
        printf("Popped: %d\n", pop(&s));
    }

    display(&s);

    return 0;
}