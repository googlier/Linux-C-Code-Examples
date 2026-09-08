#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Stack;

void initStack(Stack *s) {
    for (int i = 0; i < SIZE; i++) {
        s->data[i] = 0;
    }
}

int isEmpty(Stack *s) {
    return s->data[0] == 0;
}

void push(Stack *s, int item) {
    int top = SIZE - 1;
    while (s->data[top] != 0) {
        top--;
    }
    s->data[top] = item;
}

int pop(Stack *s) {
    int top = SIZE - 1;
    while (s->data[top] == 0) {
        top--;
    }
    int item = s->data[top];
    s->data[top] = 0;
    return item;
}

int main() {
    Stack s;
    initStack(&s);
    srand(time(0));
    for (int i = 0; i < 5; i++) {
        push(&s, rand() % 100);
    }
    printf("Stack: ");
    for (int i = SIZE - 1; i >= 0; i--) {
        if (s.data[i] != 0) {
            printf("%d ", s.data[i]);
        }
    }
    printf("\n");
    for (int i = 0; i < 5; i++) {
        printf("Popped: %d\n", pop(&s));
    }
    return 0;
}