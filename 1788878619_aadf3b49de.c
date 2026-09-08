#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct Stack {
    Node* top;
} Stack;

void push(Stack* stack, int item) {
    Node* temp = (Node*)malloc(sizeof(Node));
    temp->data = item;
    temp->next = stack->top;
    stack->top = temp;
}

int pop(Stack* stack) {
    if (stack->top == NULL) {
        printf("Stack is empty\n");
        return -1;
    }
    Node* temp = stack->top;
    int popped = temp->data;
    stack->top = temp->next;
    free(temp);
    return popped;
}

int is_empty(Stack* stack) {
    return stack->top == NULL;
}

int is_full(Stack* stack, int max) {
    return stack->top == (Node*)malloc(sizeof(Node)) * max;
}

int main() {
    srand(time(0));
    Stack stack;
    stack.top = NULL;

    int n = rand() % MAX + 1;

    for (int i = 0; i < n; i++) {
        push(&stack, rand() % 100);
    }

    while (!is_empty(&stack)) {
        printf("%d\n", pop(&stack));
    }

    return 0;
}