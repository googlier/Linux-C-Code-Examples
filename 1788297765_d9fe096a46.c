#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

typedef struct {
    Array arr;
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
        s->arr.data[++s->top] = value;
    }
}

int pop(Stack *s) {
    if (!isEmpty(s)) {
        return s->arr.data[s->top--];
    }
    return -1;
}

int main() {
    srand(time(NULL));

    Stack s;
    initStack(&s);

    for (int i = 0; i < SIZE; i++) {
        push(&s, rand() % 100);
    }

    printf("Stack elements: ");
    while (!isEmpty(&s)) {
        printf("%d ", pop(&s));
    }
    printf("\n");

    return 0;
}