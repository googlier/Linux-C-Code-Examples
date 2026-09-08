#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int top;
} Stack;

void initStack(Stack *s) {
    s->top = -1;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

int isFull(Stack *s) {
    return s->top == MAX_SIZE - 1;
}

void push(Stack *s, int value) {
    if (isFull(s)) {
        printf("Stack overflow\n");
        return;
    }
    s->data[++s->top] = value;
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack underflow\n");
        return -1;
    }
    return s->data[s->top--];
}

int main() {
    srand(time(0));
    int numOperations = rand() % 10 + 5;
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < numOperations; i++) {
        if (rand() % 2 == 0) {
            int value = rand() % 100;
            push(&stack, value);
            printf("Pushed: %d\n", value);
        } else {
            int poppedValue = pop(&stack);
            printf("Popped: %d\n", poppedValue);
        }
    }

    return 0;
}