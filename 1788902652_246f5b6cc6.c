#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int size;
    int capacity;
} Stack;

void stack_init(Stack* stack, int capacity) {
    stack->nodes = (Node*)malloc(capacity * sizeof(Node));
    stack->size = 0;
    stack->capacity = capacity;
}

void stack_push(Stack* stack, int data) {
    if (stack->size >= stack->capacity) {
        stack->capacity *= 2;
        stack->nodes = (Node*)realloc(stack->nodes, stack->capacity * sizeof(Node));
    }
    stack->nodes[stack->size].data = data;
    stack->size++;
}

int stack_pop(Stack* stack) {
    if (stack->size == 0) {
        fprintf(stderr, "Stack is empty\n");
        return -1;
    }
    stack->size--;
    return stack->nodes[stack->size].data;
}

void stack_free(Stack* stack) {
    free(stack->nodes);
    stack->nodes = NULL;
    stack->size = 0;
    stack->capacity = 0;
}

int main() {
    srand(time(NULL));
    Stack stack;
    stack_init(&stack, 10);

    for (int i = 0; i < 20; i++) {
        stack_push(&stack, rand() % 100);
    }

    printf("Stack elements: ");
    while (stack.size > 0) {
        printf("%d ", stack_pop(&stack));
    }
    printf("\n");

    stack_free(&stack);

    return 0;
}