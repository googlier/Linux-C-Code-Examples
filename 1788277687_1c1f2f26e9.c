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

void push(Stack *s, int item) {
    if (isFull(s)) {
        printf("Stack Overflow\n");
        exit(1);
    }
    s->data[s->size++] = item;
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack Underflow\n");
        exit(1);
    }
    return s->data[--s->size];
}

void reverseStack(Stack *s) {
    if (isFull(s)) {
        printf("Stack is already full\n");
        return;
    }
    int temp[MAX];
    int i;
    for (i = 0; i < s->size; i++) {
        temp[i] = pop(s);
    }
    for (i = 0; i < s->size; i++) {
        push(s, temp[i]);
    }
}

int main() {
    srand(time(0));
    Stack s;
    initStack(&s);

    int i;
    for (i = 0; i < MAX; i++) {
        push(&s, rand() % 100);
    }

    printf("Original stack:\n");
    for (i = 0; i < MAX; i++) {
        printf("%d ", pop(&s));
    }

    printf("\nReversed stack:\n");
    for (i = 0; i < MAX; i++) {
        push(&s, rand() % 100);
    }

    reverseStack(&s);

    for (i = 0; i < MAX; i++) {
        printf("%d ", pop(&s));
    }

    return 0;
}