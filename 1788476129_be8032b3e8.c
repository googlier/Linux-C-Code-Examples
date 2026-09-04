#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->size = 0;
    return stack;
}

int isEmpty(Stack* stack) {
    return stack->size == 0;
}

int isFull(Stack* stack) {
    return stack->size == MAX;
}

void push(Stack* stack, int item) {
    if (isFull(stack)) {
        printf("Stack Overflow\n");
        return;
    }
    stack->data[stack->size++] = item;
}

int pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow\n");
        return -1;
    }
    return stack->data[--stack->size];
}

void destroyStack(Stack* stack) {
    free(stack);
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
    destroyStack(stack);
}

int main() {
    srand(time(0));
    char str[MAX];
    for (int i = 0; i < MAX; i++) {
        str[i] = rand() % 26 + 'a';
    }
    printf("Original String: %s\n", str);
    reverseString(str);
    printf("Reversed String: %s\n", str);
    return 0;
}