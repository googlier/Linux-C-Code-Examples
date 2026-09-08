#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct Stack {
    int items[SIZE];
    int top;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*) malloc(sizeof(Stack));
    stack->top = -1;
    return stack;
}

int isEmpty(Stack* stack) {
    return stack->top == -1;
}

void push(Stack* stack, int item) {
    if (stack->top == SIZE - 1) {
        printf("Stack Overflow\n");
        return;
    }
    stack->items[++stack->top] = item;
}

int pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow\n");
        return -1;
    }
    return stack->items[stack->top--];
}

void reverseString(char* str) {
    Stack* stack = createStack();
    int len = strlen(str);
    
    for (int i = 0; i < len; i++) {
        push(stack, str[i]);
    }
    
    for (int i = 0; i < len; i++) {
        str[i] = pop(stack);
    }
}

int main() {
    srand(time(0));
    int num = rand() % 1000;
    char str[20];
    sprintf(str, "%d", num);
    
    printf("Original String: %s\n", str);
    reverseString(str);
    printf("Reversed String: %s\n", str);
    
    return 0;
}