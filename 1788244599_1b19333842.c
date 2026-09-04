#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node* items;
    int count;
} Stack;

Stack* create_stack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->items = (Node*)malloc(sizeof(Node) * 100);
    stack->count = 0;
    return stack;
}

void push(Stack* stack, int data) {
    stack->items[stack->count].data = data;
    stack->count++;
}

int pop(Stack* stack) {
    if (stack->count == 0) {
        fprintf(stderr, "Stack is empty\n");
        return -1;
    }
    stack->count--;
    return stack->items[stack->count].data;
}

int is_empty(Stack* stack) {
    return stack->count == 0;
}

void free_stack(Stack* stack) {
    free(stack->items);
    free(stack);
}

int main() {
    srand(time(NULL));
    Stack* stack = create_stack();
    int operations = rand() % 10 + 1;

    for (int i = 0; i < operations; i++) {
        if (rand() % 2 == 0) {
            push(stack, rand() % 100);
            printf("Pushed %d\n", rand() % 100);
        } else {
            int popped = pop(stack);
            if (popped != -1) {
                printf("Popped %d\n", popped);
            }
        }
    }

    while (!is_empty(stack)) {
        int popped = pop(stack);
        printf("Popped %d\n", popped);
    }

    free_stack(stack);
    return 0;
}