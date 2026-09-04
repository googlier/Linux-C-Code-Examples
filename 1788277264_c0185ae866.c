#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int top;
} Stack;

void initStack(Stack *stack) {
    stack->top = -1;
}

int isEmpty(Stack *stack) {
    return stack->top == -1;
}

int isFull(Stack *stack) {
    return stack->top == MAX - 1;
}

void push(Stack *stack, int value) {
    if (isFull(stack)) {
        printf("Stack Overflow\n");
        return;
    }
    stack->data[++stack->top] = value;
}

int pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow\n");
        return -1;
    }
    return stack->data[stack->top--];
}

void reverseString(char *str) {
    Stack stack;
    initStack(&stack);

    for (int i = 0; str[i] != '\0'; i++) {
        push(&stack, str[i]);
    }

    int i = 0;
    while (!isEmpty(&stack)) {
        str[i++] = pop(&stack);
    }
    str[i] = '\0';
}

int main() {
    char str[MAX];
    printf("Enter a string: ");
    fgets(str, MAX, stdin);
    str[strcspn(str, "\n")] = '\0'; // Remove newline character

    reverseString(str);

    printf("Reversed string: %s\n", str);

    return 0;
}