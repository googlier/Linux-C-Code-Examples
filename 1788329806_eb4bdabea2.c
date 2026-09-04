#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} Stack;

void initStack(Stack *s) {
    s->size = 0;
}

int isEmpty(Stack *s) {
    return s->size == 0;
}

int isFull(Stack *s) {
    return s->size == MAX;
}

void push(Stack *s, int value) {
    if (isFull(s)) {
        printf("Stack is full!\n");
        return;
    }
    s->data[s->size++] = value;
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty!\n");
        return -1;
    }
    return s->data[--s->size];
}

int peek(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty!\n");
        return -1;
    }
    return s->data[s->size - 1];
}

int main() {
    srand(time(NULL));
    Stack s;
    initStack(&s);

    for (int i = 0; i < 10; i++) {
        int num = rand() % 100;
        push(&s, num);
        printf("Pushed: %d\n", num);
    }

    printf("Top element: %d\n", peek(&s));

    while (!isEmpty(&s)) {
        int num = pop(&s);
        printf("Popped: %d\n", num);
    }

    return 0;
}