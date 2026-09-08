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
        printf("Stack is empty\n");
        return -1;
    }
    Node* temp = stack->top;
    int popped = temp->data;
    stack->top = temp->next;
    free(temp);
    return popped;
}

void deleteStack(Stack* stack) {
    while (!isEmpty(stack)) {
        pop(stack);
    }
    free(stack);
}

int main() {
    srand(time(0));
    Stack* stack = createStack();
    int arr[10], i, j;

    // Push random numbers into stack
    for (i = 0; i < 10; i++) {
        arr[i] = rand() % 100;
        push(stack, arr[i]);
    }

    // Print stack contents
    printf("Stack contents:\n");
    for (i = 9; i >= 0; i--) {
        printf("%d\n", arr[i]);
    }

    // Pop elements from stack
    printf("Popped elements:\n");
    for (i = 0; i < 10; i++) {
        printf("%d\n", pop(stack));
    }

    // Delete stack
    deleteStack(stack);

    return 0;
}