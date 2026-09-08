#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node* elements[MAX_SIZE];
    int size;
} Stack;

void initStack(Stack* stack) {
    stack->size = 0;
}

int isEmpty(Stack* stack) {
    return stack->size == 0;
}

void push(Stack* stack, Node* node) {
    if (stack->size < MAX_SIZE) {
        stack->elements[stack->size++] = node;
    } else {
        printf("Stack overflow\n");
    }
}

Node* pop(Stack* stack) {
    if (!isEmpty(stack)) {
        Node* node = stack->elements[--stack->size];
        return node;
    } else {
        printf("Stack underflow\n");
        return NULL;
    }
}

void freeStack(Stack* stack) {
    while (!isEmpty(stack)) {
        free(pop(stack));
    }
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

    printf("Stack values: ");
    while (!isEmpty(&stack)) {
        Node* node = pop(&stack);
        printf("%d ", node->value);
        free(node);
    }

    freeStack(&stack);

    return 0;
}