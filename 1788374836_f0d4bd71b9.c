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
    int data = temp->data;
    stack->top = stack->top->next;
    free(temp);
    return data;
}

int main() {
    srand(time(0));
    Stack* stack = createStack();
    int operations = rand() % 10 + 5;

    for (int i = 0; i < operations; i++) {
        int choice = rand() % 2;
        if (choice == 0) {
            int data = rand() % 100;
            push(stack, data);
            printf("Pushed: %d\n", data);
        } else {
            int data = pop(stack);
            printf("Popped: %d\n", data);
        }
    }

    while (!isEmpty(stack)) {
        int data = pop(stack);
        printf("Final Popped: %d\n", data);
    }

    free(stack);
    return 0;
}