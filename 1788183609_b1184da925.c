#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Stack;

void initializeStack(Stack *s) {
    s->count = 0;
}

int isEmpty(Stack *s) {
    return s->count == 0;
}

int isFull(Stack *s) {
    return s->count == ARRAY_SIZE;
}

void push(Stack *s, int item) {
    if (isFull(s)) {
        printf("Stack Overflow\n");
        exit(1);
    }
    s->data[s->count++] = item;
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack Underflow\n");
        exit(1);
    }
    return s->data[--s->count];
}

int main() {
    Stack myStack;
    initializeStack(&myStack);

    srand(time(NULL));

    for (int i = 0; i < ARRAY_SIZE; i++) {
        push(&myStack, rand() % 100);
    }

    while (!isEmpty(&myStack)) {
        printf("%d ", pop(&myStack));
    }

    return 0;
}