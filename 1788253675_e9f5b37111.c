#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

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

void display(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return;
    }
    for (int i = s->top; i >= 0; i--) {
        printf("%d ", s->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Stack s;
    initStack(&s);

    for (int i = 0; i < MAX; i++) {
        push(&s, rand() % 100);
    }

    printf("Original Stack: ");
    display(&s);

    printf("Popped elements: ");
    for (int i = 0; i < MAX; i++) {
        printf("%d ", pop(&s));
    }
    printf("\n");

    printf("Remaining Stack: ");
    display(&s);

    return 0;
}