#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
    if (isFull(s)) {
        printf("Stack Overflow\n");
    } else {
        s->data[++s->top] = value;
    }
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack Underflow\n");
        return -1;
    } else {
        return s->data[s->top--];
    }
}

void display(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is Empty\n");
    } else {
        for (int i = s->top; i >= 0; i--) {
            printf("%d ", s->data[i]);
        }
        printf("\n");
    }
}

int main() {
    Stack s;
    initStack(&s);
    srand(time(0));

    for (int i = 0; i < 10; i++) {
        push(&s, rand() % 100);
    }

    printf("Stack Contents:\n");
    display(&s);

    printf("Popped Element: %d\n", pop(&s));
    printf("Popped Element: %d\n", pop(&s));

    printf("Updated Stack Contents:\n");
    display(&s);

    return 0;
}