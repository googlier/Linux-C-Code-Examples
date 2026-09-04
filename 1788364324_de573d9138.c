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
    Node* temp = (Node*)malloc(sizeof(Node));
    temp->data = item;
    temp->next = stack->top;
    stack->top = temp;
}

int pop(Stack* stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow\n");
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
        printf("Stack is empty\n");
        return -1;
    }
    return stack->top->data;
}

int main() {
    Stack* stack = createStack();
    srand(time(0));
    int operations = rand() % 10 + 1;
    for (int i = 0; i < operations; i++) {
        int choice = rand() % 3 + 1;
        if (choice == 1) {
            int item = rand() % 100;
            push(stack, item);
            printf("Pushed %d onto the stack\n", item);
        } else if (choice == 2) {
            int item = pop(stack);
            if (item != -1) {
                printf("Popped %d from the stack\n", item);
            }
        } else {
            if (!isEmpty(stack)) {
                printf("Top of stack: %d\n", peek(stack));
            } else {
                printf("Stack is empty\n");
            }
        }
    }
    return 0;
}