```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node** elements;
    int size;
    int capacity;
} Stack;

Stack* create_stack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->elements = (Node**)malloc(sizeof(Node*) * 10);
    stack->size = 0;
    stack->capacity = 10;
    return stack;
}

void push(Stack* stack, Node* node) {
    if (stack->size >= stack->capacity) {
        stack->capacity *= 2;
        stack->elements = (Node**)realloc(stack->elements, sizeof(Node*) * stack->capacity);
    }
    stack->elements[stack->size++] = node;
}

Node* pop(Stack* stack) {
    if (stack->size == 0) {
        return NULL;
    }
    return stack->elements[--stack->size];
}

void free_stack(Stack* stack) {
    for (int i = 0; i < stack->size; i++) {
        free(stack->elements[i]);
    }
    free(stack->elements);
    free(stack);
}

int main() {
    srand(time(NULL));
    Stack* stack = create_stack();

    for (int i = 0; i < 10; i++) {
        Node* node = (Node*)malloc(sizeof(Node));
        node->data = rand() % 100;
        push(stack, node);
    }

    printf("Stack elements: ");
    while (Node* node = pop(stack)) {
        printf("%d ", node->data);
        free(node);
    }

    free_stack(stack);
    return 0;
}
```