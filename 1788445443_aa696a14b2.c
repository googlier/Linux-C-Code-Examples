#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node *items;
    int size;
    int capacity;
} Stack;

void initStack(Stack *stack) {
    stack->items = (Node *)malloc(MAX * sizeof(Node));
    stack->size = 0;
    stack->capacity = MAX;
}

void push(Stack *stack, Node item) {
    if (stack->size >= stack->capacity) {
        stack->capacity *= 2;
        stack->items = (Node *)realloc(stack->items, stack->capacity * sizeof(Node));
    }
    stack->items[stack->size++] = item;
}

Node pop(Stack *stack) {
    if (stack->size == 0) {
        printf("Stack is empty\n");
        exit(1);
    }
    return stack->items[--stack->size];
}

int isEmpty(Stack *stack) {
    return stack->size == 0;
}

void deleteStack(Stack *stack) {
    free(stack->items);
    stack->items = NULL;
    stack->size = 0;
    stack->capacity = 0;
}

int main() {
    srand(time(NULL));

    Stack stack;
    initStack(&stack);

    for (int i = 0; i < 10; i++) {
        Node item = {rand() % 100};
        push(&stack, item);
    }

    while (!isEmpty(&stack)) {
        Node item = pop(&stack);
        printf("Popped %d\n", item.value);
    }

    deleteStack(&stack);

    return 0;
}