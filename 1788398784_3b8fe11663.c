#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node* items[MAX_SIZE];
    int size;
} Stack;

void initStack(Stack* stack) {
    stack->size = 0;
}

void push(Stack* stack, Node* item) {
    if (stack->size < MAX_SIZE) {
        stack->items[stack->size] = item;
        stack->size++;
    }
}

Node* pop(Stack* stack) {
    if (stack->size > 0) {
        stack->size--;
        return stack->items[stack->size];
    }
    return NULL;
}

int isEmpty(Stack* stack) {
    return stack->size == 0;
}

int main() {
    srand(time(NULL));
    Stack stack;
    initStack(&stack);

    for (int i = 0; i < 10; i++) {
        Node* node = (Node*)malloc(sizeof(Node));
        node->value = rand() % 100;
        push(&stack, node);
    }

    while (!isEmpty(&stack)) {
        Node* node = pop(&stack);
        printf("Popped: %d\n", node->value);
        free(node);
    }

    return 0;
}