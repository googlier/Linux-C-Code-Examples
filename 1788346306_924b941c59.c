#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int top;
} Stack;

void initStack(Stack *stack) {
    stack->top = -1;
}

int isEmpty(Stack *stack) {
    return stack->top == -1;
}

int isFull(Stack *stack) {
    return stack->top == MAX_SIZE - 1;
}

void push(Stack *stack, int item) {
    if (isFull(stack)) {
        printf("Stack Overflow\n");
        return;
    }
    stack->data[++stack->top] = item;
}

int pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow\n");
        return -1;
    }
    return stack->data[stack->top--];
}

int main() {
    srand(time(NULL));
    Stack stack;
    initStack(&stack);

    int numbers[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int randomIndex;
    int sum = 0;

    for (int i = 0; i < 5; i++) {
        randomIndex = rand() % 10;
        push(&stack, numbers[randomIndex]);
        sum += numbers[randomIndex];
    }

    printf("Sum of numbers: %d\n", sum);

    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }

    return 0;
}