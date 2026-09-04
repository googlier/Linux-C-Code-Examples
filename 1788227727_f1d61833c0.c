#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Stack;

void init_stack(Stack *s) {
    s->size = 0;
}

int is_empty(Stack *s) {
    return s->size == 0;
}

void push(Stack *s, int value) {
    if (s->size < MAX_SIZE) {
        s->data[s->size++] = value;
    }
}

int pop(Stack *s) {
    if (!is_empty(s)) {
        return s->data[--s->size];
    }
    return -1; // Return an error value for empty stack
}

int peek(Stack *s) {
    if (!is_empty(s)) {
        return s->data[s->size - 1];
    }
    return -1; // Return an error value for empty stack
}

void solve_problems(Stack *s) {
    push(s, 10);
    push(s, 20);
    push(s, 30);

    printf("Top element: %d\n", peek(s));

    printf("Popped element: %d\n", pop(s));
    printf("Top element after pop: %d\n", peek(s));

    while (!is_empty(s)) {
        printf("Popped element: %d\n", pop(s));
    }
}

int main() {
    Stack s;
    init_stack(&s);
    solve_problems(&s);
    return 0;
}