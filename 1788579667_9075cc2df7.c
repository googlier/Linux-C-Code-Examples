#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5
static int count = 0;
static void* objects[MAX_OBJECTS];

void* create_object(size_t size) {
    if (count >= MAX_OBJECTS) {
        return NULL;
    }
    void* obj = malloc(size);
    if (obj) {
        objects[count++] = obj;
    }
    return obj;
}

void destroy_objects() {
    for (int i = 0; i < count; i++) {
        free(objects[i]);
    }
    count = 0;
}

// Problem: Implement a simple stack using a linked list
typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct Stack {
    Node* top;
} Stack;

Stack* create_stack() {
    return (Stack*)create_object(sizeof(Stack));
}

void push(Stack* stack, int data) {
    Node* new_node = (Node*)create_object(sizeof(Node));
    new_node->data = data;
    new_node->next = stack->top;
    stack->top = new_node;
}

int pop(Stack* stack) {
    if (stack->top == NULL) {
        return -1;
    }
    Node* temp = stack->top;
    int data = temp->data;
    stack->top = stack->top->next;
    free(temp);
    return data;
}

int is_empty(Stack* stack) {
    return stack->top == NULL;
}

int main() {
    srand(time(0));
    Stack* stack = create_stack();

    for (int i = 0; i < 10; i++) {
        push(stack, rand() % 100);
    }

    while (!is_empty(stack)) {
        printf("%d\n", pop(stack));
    }

    destroy_objects();
    return 0;
}