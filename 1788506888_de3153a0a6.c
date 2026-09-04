#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->count = 0;
    return stack;
}

int isEmpty(Stack* stack) {
    return stack->count == 0;
}

int isFull(Stack* stack) {
    return stack->count == SIZE;
}

void push(Stack* stack, int item) {
    if (isFull(stack)) {
        printf("Stack overflow\n");
    } else {
        stack->data[stack->count++] = item;
    }
}

int pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack underflow\n");
        return -1;
    } else {
        return stack->data[--stack->count];
    }
}

void displayStack(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty\n");
    } else {
        printf("Stack elements: ");
        for (int i = stack->count - 1; i >= 0; i--) {
            printf("%d ", stack->data[i]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));
    Stack* stack = createStack();

    for (int i = 0; i < 15; i++) {
        push(stack, rand() % 100);
    }

    displayStack(stack);

    for (int i = 0; i < 5; i++) {
        pop(stack);
    }

    displayStack(stack);

    return 0;
}