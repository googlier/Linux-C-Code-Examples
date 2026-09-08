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
    } else {
        printf("Stack overflow\n");
    }
}

int pop(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->data[--stack->size];
    } else {
        printf("Stack underflow\n");
        return -1;
    }
}

void reverseString(char *str) {
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < strlen(str); i++) {
        push(&stack, str[i]);
    }

    for (int i = 0; i < strlen(str); i++) {
        str[i] = pop(&stack);
    }
}

int main() {
    srand(time(0));
    char str[MAX_SIZE];

    int length = rand() % 20 + 1;
    for (int i = 0; i < length; i++) {
        str[i] = 'a' + rand() % 26;
    }
    str[length] = '\0';

    reverseString(str);

    printf("Original: %s\n", str);
    printf("Reversed: %s\n", str);

    return 0;
}