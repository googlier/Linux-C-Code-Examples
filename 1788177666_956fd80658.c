#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int size;
    int data[MAX];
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
        printf("Stack overflow\n");
        return;
    }
    s->data[s->size++] = value;
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack underflow\n");
        return -1;
    }
    return s->data[--s->size];
}

int peek(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return -1;
    }
    return s->data[s->size - 1];
}

int main() {
    srand(time(0));
    Stack s;
    initStack(&s);

    for (int i = 0; i < 10; i++) {
        push(&s, rand() % 100);
    }

    printf("Stack elements: ");
    while (!isEmpty(&s)) {
        printf("%d ", pop(&s));
    }

    return 0;
}