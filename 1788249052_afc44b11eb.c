#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int data;
} Node;

typedef struct {
    Node* elements;
    int top;
    int capacity;
} Stack;

Stack* createStack(int capacity) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->elements = (Node*)malloc(capacity * sizeof(Node));
    stack->top = -1;
    stack->capacity = capacity;
    return stack;
}

int isFull(Stack* stack) {
    return stack->top == stack->capacity - 1;
}

int isEmpty(Stack* stack) {
    return stack->top == -1;
}

void push(Stack* stack, Node item) {
    if (isFull(stack)) {
        printf("Stack Overflow\n");
        return;
    }
    stack->elements[++stack->top] = item;
}

Node pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow\n");
        Node item = {0};
        return item;
    }
    return stack->elements[stack->top--];
}

void deleteStack(Stack* stack) {
    free(stack->elements);
    free(stack);
}

int main() {
    srand(time(0));
    int array[SIZE];
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 1000;
    }

    Stack* stack = createStack(SIZE);

    for (int i = 0; i < SIZE; i++) {
        Node item = {array[i]};
        push(stack, item);
    }

    printf("Popped elements:\n");
    while (!isEmpty(stack)) {
        Node item = pop(stack);
        printf("%d\n", item.data);
    }

    deleteStack(stack);

    return 0;
}