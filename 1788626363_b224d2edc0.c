#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Stack;

void init_stack(Stack *stack) {
    stack->size = 0;
}

int is_empty(Stack *stack) {
    return stack->size == 0;
}

int is_full(Stack *stack) {
    return stack->size == MAX_NUM;
}

void push(Stack *stack, int value) {
    if (is_full(stack)) {
        printf("Stack Overflow\n");
        return;
    }
    stack->data[stack->size++] = value;
}

int pop(Stack *stack) {
    if (is_empty(stack)) {
        printf("Stack Underflow\n");
        return -1;
    }
    return stack->data[--stack->size];
}

int main() {
    Stack stack;
    init_stack(&stack);

    srand(time(NULL));

    for (int i = 0; i < MAX_NUM; i++) {
        int value = rand() % 100;
        push(&stack, value);
    }

    printf("Popped values: ");
    while (!is_empty(&stack)) {
        printf("%d ", pop(&stack));
    }
    printf("\n");

    return 0;
}