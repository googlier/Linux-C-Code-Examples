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
        printf("Stack is Empty\n");
        return -1;
    }
    return stack->top->data;
}

int main() {
    srand(time(0));
    int size = rand() % 10 + 1;
    Stack* stack = createStack();

    printf("Pushing %d elements onto the stack\n", size);
    for (int i = 0; i < size; i++) {
        int value = rand() % 100;
        push(stack, value);
        printf("%d ", value);
    }

    printf("\n\nPopping elements from the stack\n");
    while (!isEmpty(stack)) {
        printf("%d ", pop(stack));
    }

    printf("\n\n");

    return 0;
}