#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX 5

typedef struct {
    int data[MAX];
    int top;
} Stack;

Stack* getInstance() {
    static Stack *instance = NULL;
    if (instance == NULL) {
        instance = (Stack*) malloc(sizeof(Stack));
        instance->top = -1;
    }
    return instance;
}

void push(int value) {
    Stack *stack = getInstance();
    if (stack->top == MAX - 1) {
        printf("Stack Overflow\n");
        return;
    }
    stack->data[++stack->top] = value;
}

int pop() {
    Stack *stack = getInstance();
    if (stack->top == -1) {
        printf("Stack Underflow\n");
        return -1;
    }
    return stack->data[stack->top--];
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    push(randomValue);
    printf("Pushed value: %d\n", randomValue);
    int poppedValue = pop();
    printf("Popped value: %d\n", poppedValue);
    return 0;
}