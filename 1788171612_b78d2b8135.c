#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton pattern implementation
typedef struct {
    int data[SIZE];
    int top;
} Stack;

Stack* stack_create() {
    Stack* s = (Stack*)malloc(sizeof(Stack));
    s->top = -1;
    return s;
}

int stack_is_empty(Stack* s) {
    return s->top == -1;
}

int stack_is_full(Stack* s) {
    return s->top == SIZE - 1;
}

void stack_push(Stack* s, int value) {
    if (!stack_is_full(s)) {
        s->data[++s->top] = value;
    } else {
        printf("Stack overflow!\n");
    }
}

int stack_pop(Stack* s) {
    if (!stack_is_empty(s)) {
        return s->data[s->top--];
    } else {
        printf("Stack underflow!\n");
        return -1;
    }
}

void stack_display(Stack* s) {
    if (!stack_is_empty(s)) {
        for (int i = s->top; i >= 0; i--) {
            printf("%d ", s->data[i]);
        }
        printf("\n");
    } else {
        printf("Stack is empty!\n");
    }
}

int main() {
    srand(time(0));
    Stack* stack = stack_create();

    for (int i = 0; i < SIZE; i++) {
        stack_push(stack, rand() % 100);
    }

    printf("Original stack: ");
    stack_display(stack);

    int pop_value = stack_pop(stack);
    printf("Popped value: %d\n", pop_value);

    printf("Stack after popping: ");
    stack_display(stack);

    free(stack);
    return 0;
}