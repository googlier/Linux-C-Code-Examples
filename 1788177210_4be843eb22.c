#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int top;
} Stack;

Stack* getStackInstance() {
    static Stack instance;
    instance.top = -1;
    return &instance;
}

void push(Stack *s, int item) {
    if(s->top >= ARRAY_SIZE - 1) {
        printf("Stack Overflow\n");
    } else {
        s->data[++s->top] = item;
    }
}

int pop(Stack *s) {
    if(s->top == -1) {
        printf("Stack Underflow\n");
        return -1;
    } else {
        return s->data[s->top--];
    }
}

int main() {
    srand(time(0));
    Stack *stack = getStackInstance();

    for(int i = 0; i < ARRAY_SIZE; i++) {
        int randomValue = rand() % 100;
        push(stack, randomValue);
    }

    printf("Popped elements:\n");
    while(stack->top != -1) {
        printf("%d ", pop(stack));
    }

    return 0;
}