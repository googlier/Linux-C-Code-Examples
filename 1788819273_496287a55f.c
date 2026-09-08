#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int count;
} Stack;

void push(Stack *stack, int value) {
    if (stack->count < MAX_NUM) {
        stack->data[stack->count++] = value;
    }
}

int pop(Stack *stack) {
    if (stack->count > 0) {
        return stack->data[--stack->count];
    }
    return -1;
}

int isEmpty(Stack *stack) {
    return stack->count == 0;
}

int main() {
    Stack stack;
    stack.count = 0;

    srand(time(NULL));
    int randomNum = rand() % MAX_NUM;

    for (int i = 0; i < randomNum; i++) {
        push(&stack, i);
    }

    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }

    return 0;
}