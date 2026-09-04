#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct Stack {
    Node* top;
} Stack;

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->top = NULL;
    return stack;
}

int isEmpty(Stack* stack) {
    return stack->top == NULL;
}

void push(Stack* stack, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = stack->top;
    stack->top = newNode;
}

int pop(Stack* stack) {
    if (isEmpty(stack)) {
        return -1;
    }
    Node* temp = stack->top;
    int popped = temp->data;
    stack->top = temp->next;
    free(temp);
    return popped;
}

int peek(Stack* stack) {
    if (isEmpty(stack)) {
        return -1;
    }
    return stack->top->data;
}

void deleteStack(Stack* stack) {
    while (!isEmpty(stack)) {
        pop(stack);
    }
    free(stack);
}

int main() {
    srand(time(0));
    int n = rand() % 10 + 1;
    Stack* stack = createStack();

    printf("Pushing %d elements onto the stack\n", n);
    for (int i = 0; i < n; i++) {
        int value = rand() % 100;
        push(stack, value);
        printf("Pushed: %d\n", value);
    }

    printf("\nPopping elements from the stack\n");
    while (!isEmpty(stack)) {
        int value = pop(stack);
        printf("Popped: %d\n", value);
    }

    deleteStack(stack);
    return 0;
}