#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Stack;

void initStack(Stack *s) {
    s->count = 0;
}

int isEmpty(Stack *s) {
    return s->count == 0;
}

int isFull(Stack *s) {
    return s->count == SIZE;
}

void push(Stack *s, int value) {
    if (isFull(s)) {
        printf("Stack is full\n");
        return;
    }
    s->data[s->count++] = value;
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return -1;
    }
    return s->data[--s->count];
}

int main() {
    Stack s;
    initStack(&s);

    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        push(&s, rand() % 100);
    }

    printf("Popped elements: ");
    while (!isEmpty(&s)) {
        printf("%d ", pop(&s));
    }
    printf("\n");

    return 0;
}