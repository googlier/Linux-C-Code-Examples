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

void push(Stack* stack, int item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
    newNode->next = stack->top;
    stack->top = newNode;
}

int pop(Stack* stack) {
    if (isEmpty(stack)) {
        fprintf(stderr, "Stack Underflow\n");
        exit(EXIT_FAILURE);
    }
    Node* temp = stack->top;
    int poppedItem = temp->data;
    stack->top = temp->next;
    free(temp);
    return poppedItem;
}

int peek(Stack* stack) {
    if (isEmpty(stack)) {
        fprintf(stderr, "Stack is Empty\n");
        exit(EXIT_FAILURE);
    }
    return stack->top->data;
}

int main() {
    srand(time(NULL));
    Stack* stack = createStack();
    int operations = 10;
    for (int i = 0; i < operations; i++) {
        int choice = rand() % 4 + 1;
        switch (choice) {
            case 1:
                int item = rand() % 100;
                push(stack, item);
                printf("Pushed %d onto stack\n", item);
                break;
            case 2:
                printf("Popped %d from stack\n", pop(stack));
                break;
            case 3:
                if (!isEmpty(stack)) {
                    printf("Top element is %d\n", peek(stack));
                } else {
                    printf("Stack is empty\n");
                }
                break;
            case 4:
                printf("Stack size is %d\n", operations - i);
                break;
        }
    }
    return 0;
}