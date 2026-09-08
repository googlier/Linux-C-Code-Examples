#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->size = 0;
    return stack;
}

void push(Stack* stack, int item) {
    if (stack->size < MAX_SIZE) {
        stack->data[stack->size++] = item;
    }
}

int pop(Stack* stack) {
    if (stack->size > 0) {
        return stack->data[--stack->size];
    }
    return -1;
}

int isFull(Stack* stack) {
    return stack->size == MAX_SIZE;
}

int isEmpty(Stack* stack) {
    return stack->size == 0;
}

void reverseString(char* str) {
    Stack* stack = createStack();
    int length = strlen(str);
    for (int i = 0; i < length; i++) {
        push(stack, str[i]);
    }
    for (int i = 0; i < length; i++) {
        str[i] = pop(stack);
    }
    free(stack);
}

int main() {
    char str[MAX_SIZE];
    printf("Enter a string: ");
    scanf("%s", str);
    reverseString(str);
    printf("Reversed string: %s\n", str);
    return 0;
}