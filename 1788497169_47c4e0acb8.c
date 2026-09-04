#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node *nodes;
    int size;
} Stack;

Stack* create_stack(int capacity) {
    Stack *stack = (Stack*)malloc(sizeof(Stack));
    stack->nodes = (Node*)malloc(capacity * sizeof(Node));
    stack->size = 0;
    return stack;
}

void push(Stack *stack, int data) {
    stack->nodes[stack->size].data = data;
    stack->size++;
}

int pop(Stack *stack) {
    if (stack->size == 0) {
        printf("Stack is empty\n");
        return -1;
    }
    int data = stack->nodes[stack->size - 1].data;
    stack->size--;
    return data;
}

void delete_stack(Stack *stack) {
    free(stack->nodes);
    free(stack);
}

int main() {
    srand(time(NULL));
    int capacity = 10;
    Stack *stack = create_stack(capacity);

    for (int i = 0; i < capacity; i++) {
        push(stack, rand() % 100);
    }

    printf("Popped elements: ");
    for (int i = 0; i < capacity; i++) {
        printf("%d ", pop(stack));
    }
    printf("\n");

    delete_stack(stack);
    return 0;
}