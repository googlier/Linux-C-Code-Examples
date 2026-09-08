#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Stack;

void initStack(Stack *s) {
    s->size = 0;
}

int isEmpty(Stack *s) {
    return s->size == 0;
}

void push(Stack *s, int value) {
    if (s->size < MAX_NUM) {
        s->data[s->size++] = value;
    }
}

int pop(Stack *s) {
    if (!isEmpty(s)) {
        return s->data[--s->size];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < 10; i++) {
        push(&stack, rand() % 100);
    }

    printf("Stack contents: ");
    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }
    printf("\n");

    return 0;
}