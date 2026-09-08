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

void push(Stack* stack, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = stack->top;
    stack->top = newNode;
}

int pop(Stack* stack) {
    if (stack->top == NULL) {
        printf("Stack is empty\n");
        return -1;
    }
    Node* temp = stack->top;
    int data = temp->data;
    stack->top = stack->top->next;
    free(temp);
    return data;
}

int isFull(Stack* stack) {
    Node* temp = (Node*)malloc(sizeof(Node));
    if (temp == NULL) {
        free(temp);
        return 1;
    }
    free(temp);
    return 0;
}

int isEmpty(Stack* stack) {
    return stack->top == NULL;
}

void deleteStack(Stack* stack) {
    Node* temp;
    while (stack->top != NULL) {
        temp = stack->top;
        stack->top = stack->top->next;
        free(temp);
    }
    free(stack);
}

int main() {
    srand(time(NULL));
    Stack* stack = createStack();

    for (int i = 0; i < 10; i++) {
        if (isFull(stack)) {
            printf("Stack is full, cannot push\n");
        } else {
            push(stack, rand() % 100);
        }
    }

    printf("Popped elements: ");
    while (!isEmpty(stack)) {
        printf("%d ", pop(stack));
    }
    printf("\n");

    deleteStack(stack);

    return 0;
}