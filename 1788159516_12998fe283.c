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

void push(Stack *s, int item) {
    if (isFull(s)) {
        printf("Stack overflow\n");
        exit(1);
    }
    s->data[++s->top] = item;
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack underflow\n");
        exit(1);
    }
    return s->data[s->top--];
}

void sortStack(Stack *s) {
    Stack temp;
    initStack(&temp);

    while (!isEmpty(s)) {
        int tempVal = pop(s);
        while (!isEmpty(&temp) && temp.data[temp.top] > tempVal) {
            push(s, pop(&temp));
        }
        push(&temp, tempVal);
    }

    while (!isEmpty(&temp)) {
        push(s, pop(&temp));
    }
}

int main() {
    Stack stack;
    initStack(&stack);

    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        push(&stack, rand() % 100);
    }

    printf("Original Stack: ");
    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }

    sortStack(&stack);

    printf("\nSorted Stack: ");
    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }

    return 0;
}