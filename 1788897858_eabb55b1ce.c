#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    int data;
} Node;

typedef struct {
    Node *nodes;
    int size;
} Stack;

Stack* create_stack() {
    Stack *stack = (Stack*)malloc(sizeof(Stack));
    stack->nodes = (Node*)malloc(MAX_LEN * sizeof(Node));
    stack->size = 0;
    return stack;
}

void push(Stack *stack, int data) {
    stack->nodes[stack->size].data = data;
    stack->size++;
}

int pop(Stack *stack) {
    if (stack->size > 0) {
        stack->size--;
        return stack->nodes[stack->size].data;
    }
    return -1;
}

int is_empty(Stack *stack) {
    return stack->size == 0;
}

void destroy_stack(Stack *stack) {
    free(stack->nodes);
    free(stack);
}

int main() {
    srand(time(NULL));

    Stack *stack = create_stack();

    for (int i = 0; i < 10; i++) {
        push(stack, rand() % 100);
    }

    printf("Popped elements: ");
    while (!is_empty(stack)) {
        printf("%d ", pop(stack));
    }
    printf("\n");

    destroy_stack(stack);

    return 0;
}