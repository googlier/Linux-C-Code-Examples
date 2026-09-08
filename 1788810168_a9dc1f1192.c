#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Node;

typedef struct {
    Node* elements;
    int count;
} Stack;

Stack* create_stack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->elements = (Node*)malloc(ARRAY_SIZE * sizeof(Node));
    stack->count = 0;
    return stack;
}

void push(Stack* stack, int value) {
    if (stack->count >= ARRAY_SIZE) {
        printf("Stack overflow\n");
        return;
    }
    stack->elements[stack->count].value = value;
    stack->count++;
}

int pop(Stack* stack) {
    if (stack->count == 0) {
        printf("Stack underflow\n");
        return -1;
    }
    stack->count--;
    return stack->elements[stack->count].value;
}

void destroy_stack(Stack* stack) {
    free(stack->elements);
    free(stack);
}

int main() {
    srand(time(0));

    Stack* stack = create_stack();

    for (int i = 0; i < ARRAY_SIZE; i++) {
        push(stack, rand() % 100);
    }

    printf("Popped elements: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", pop(stack));
    }
    printf("\n");

    destroy_stack(stack);

    return 0;
}