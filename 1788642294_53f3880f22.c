#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int data[SIZE];
    int count;
} Stack;

void initStack(Stack *stack) {
    stack->count = 0;
}

int isEmpty(Stack *stack) {
    return stack->count == 0;
}

void push(Stack *stack, int value) {
    if (stack->count < SIZE) {
        stack->data[stack->count++] = value;
    } else {
        printf("Stack Overflow\n");
    }
}

int pop(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->data[--stack->count];
    } else {
        printf("Stack Underflow\n");
        return -1;
    }
}

void *threadFunc(void *arg) {
    Stack *stack = (Stack *)arg;
    for (int i = 0; i < 10; i++) {
        push(stack, rand() % 100);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    Stack stack;
    initStack(&stack);

    pthread_t threads[5];
    for (int i = 0; i < 5; i++) {
        pthread_create(&threads[i], NULL, threadFunc, &stack);
    }

    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }

    return 0;
}