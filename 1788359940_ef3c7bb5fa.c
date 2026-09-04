#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node **items;
    int count;
    int capacity;
} Stack;

Stack* create_stack() {
    Stack *stack = (Stack*)malloc(sizeof(Stack));
    stack->items = (Node**)malloc(10 * sizeof(Node*));
    stack->count = 0;
    stack->capacity = 10;
    return stack;
}

void push(Stack *stack, Node *item) {
    if (stack->count == stack->capacity) {
        stack->capacity *= 2;
        stack->items = (Node**)realloc(stack->items, stack->capacity * sizeof(Node*));
    }
    stack->items[stack->count++] = item;
}

Node* pop(Stack *stack) {
    if (stack->count == 0) return NULL;
    return stack->items[--stack->count];
}

Node* peek(Stack *stack) {
    if (stack->count == 0) return NULL;
    return stack->items[stack->count - 1];
}

void free_stack(Stack *stack) {
    for (int i = 0; i < stack->count; i++) {
        free(stack->items[i]);
    }
    free(stack->items);
    free(stack);
}

int main() {
    srand(time(NULL));
    Stack *stack = create_stack();
    for (int i = 0; i < 10; i++) {
        Node *node = (Node*)malloc(sizeof(Node));
        node->value = rand() % 100;
        push(stack, node);
    }
    printf("Stack contents: ");
    while (Node *node = pop(stack)) {
        printf("%d ", node->value);
        free(node);
    }
    free_stack(stack);
    return 0;
}