#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* custom_malloc(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

void custom_free(void* ptr) {
    free(ptr);
}

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct Stack {
    Node* top;
} Stack;

Stack* create_stack() {
    Stack* stack = (Stack*)custom_malloc(sizeof(Stack));
    stack->top = NULL;
    return stack;
}

void push(Stack* stack, int data) {
    Node* new_node = (Node*)custom_malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = stack->top;
    stack->top = new_node;
}

int pop(Stack* stack) {
    if (stack->top == NULL) {
        fprintf(stderr, "Stack is empty\n");
        exit(1);
    }
    Node* temp = stack->top;
    int data = temp->data;
    stack->top = temp->next;
    custom_free(temp);
    return data;
}

int is_empty(Stack* stack) {
    return stack->top == NULL;
}

int main() {
    srand(time(NULL));
    Stack* stack = create_stack();
    for (int i = 0; i < SIZE; i++) {
        push(stack, rand() % 100);
    }
    while (!is_empty(stack)) {
        printf("%d ", pop(stack));
    }
    custom_free(stack);
    return 0;
}