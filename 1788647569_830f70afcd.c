#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Stack;

void initStack(Stack *stack) {
    stack->size = 0;
}

int isEmpty(Stack *stack) {
    return stack->size == 0;
}

void push(Stack *stack, int value) {
    if (stack->size < MAX_SIZE) {
        stack->data[stack->size++] = value;
    }
}

int pop(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->data[--stack->size];
    }
    return -1;
}

void reverseString(char *str) {
    int length = strlen(str);
    Stack stack;
    initStack(&stack);
    for (int i = 0; i < length; i++) {
        push(&stack, str[i]);
    }
    for (int i = 0; i < length; i++) {
        str[i] = pop(&stack);
    }
}

int main() {
    srand(time(0));
    char str[MAX_SIZE];
    int length = rand() % (MAX_SIZE - 2) + 3;
    for (int i = 0; i < length; i++) {
        str[i] = rand() % 26 + 'a';
    }
    str[length] = '\0';
    reverseString(str);
    printf("Original: %s\n", str);
    printf("Reversed: %s\n", str);
    return 0;
}