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

void reverseString(char* str) {
    int len = strlen(str);
    Stack* stack = createStack();

    for (int i = 0; i < len; i++) {
        push(stack, str[i]);
    }

    for (int i = 0; i < len; i++) {
        str[i] = pop(stack);
    }

    free(stack);
}

int main() {
    char str[] = "Hello, World!";
    reverseString(str);
    printf("%s\n", str);
    return 0;
}