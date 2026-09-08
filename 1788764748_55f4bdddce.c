#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int top;
} Stack;

Stack* createStack() {
    Stack *s = (Stack*)malloc(sizeof(Stack));
    s->top = -1;
    return s;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

void push(Stack *s, int item) {
    if (s->top >= SIZE - 1) {
        printf("Stack Overflow\n");
        exit(1);
    }
    s->data[++s->top] = item;
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack Underflow\n");
        exit(1);
    }
    return s->data[s->top--];
}

int peek(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack Underflow\n");
        exit(1);
    }
    return s->data[s->top];
}

void display(Stack *s) {
    printf("Stack: ");
    for (int i = 0; i <= s->top; i++) {
        printf("%d ", s->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Stack *stack = createStack();
    int item;

    for (int i = 0; i < SIZE; i++) {
        item = rand() % 100;
        push(stack, item);
    }

    display(stack);

    printf("Popped item: %d\n", pop(stack));

    display(stack);

    printf("Top item: %d\n", peek(stack));

    free(stack);
    return 0;
}