#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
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

void push(Stack* stack, int item) {
    if (stack->top == MAX_SIZE - 1) {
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
        printf("Stack is empty\n");
        return -1;
    }
    return stack->data[stack->top];
}

void reverseString(char* str) {
    int len = strlen(str);
    Stack* stack = createStack();

    for (int i = 0; i < len; i++) {
        push(stack, str[i]);
    }

    for (int i = 0; i < len; i++) {
        str[i] = pop(stack);
    }

    free(stack);
}

int main() {
    srand(time(NULL));
    char str[MAX_SIZE];

    for (int i = 0; i < MAX_SIZE - 1; i++) {
        str[i] = 'a' + rand() % 26;
    }
    str[MAX_SIZE - 1] = '\0';

    printf("Original String: %s\n", str);
    reverseString(str);
    printf("Reversed String: %s\n", str);

    return 0;
}