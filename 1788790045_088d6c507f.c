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
        printf("Stack Overflow\n");
        return;
    }
    s->data[s->size++] = value;
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack Underflow\n");
        return -1;
    }
    return s->data[--s->size];
}

void display(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack elements: ");
    for (int i = 0; i < s->size; i++) {
        printf("%d ", s->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Stack s;
    initStack(&s);

    for (int i = 0; i < 10; i++) {
        push(&s, rand() % 100);
    }

    display(&s);

    for (int i = 0; i < 5; i++) {
        int value = pop(&s);
        if (value != -1) {
            printf("Popped value: %d\n", value);
        }
    }

    display(&s);

    return 0;
}