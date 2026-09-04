#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

typedef struct {
    int data[MAX];
    int top;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->top = -1;
    return stack;
}

int isEmpty(Stack* stack) {
    return stack->top == -1;
}

int isFull(Stack* stack) {
    return stack->top == MAX - 1;
}

void push(Stack* stack, int item) {
    if (isFull(stack)) {
        printf("Stack Overflow\n");
        return;
    }
    stack->data[++stack->top] = item;
}

int pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow\n");
        return -1;
    }
    return stack->data[stack->top--];
}

int peek(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is Empty\n");
        return -1;
    }
    return stack->data[stack->top];
}

int main() {
    srand(time(0));
    int num = rand() % 100;
    printf("Random number: %d\n", num);

    Stack* stack = createStack();
    int reversedNum = 0;
    int temp = num;

    while (temp != 0) {
        push(stack, temp % 10);
        temp /= 10;
    }

    while (!isEmpty(stack)) {
        reversedNum = reversedNum * 10 + pop(stack);
    }

    printf("Reversed number: %d\n", reversedNum);

    free(stack);
    return 0;
}