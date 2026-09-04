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
    srand(time(0));
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < 15; i++) {
        push(&stack, rand() % 100);
    }

    printf("Popped elements: ");
    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }
    printf("\n");

    return 0;
}