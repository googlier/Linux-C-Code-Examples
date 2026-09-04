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

void initStack(Stack* stack) {
    stack->top = NULL;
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
    stack->top = temp->next;
    free(temp);
    return data;
}

void reverseString(char* str) {
    Stack stack;
    initStack(&stack);
    int length = 0;
    while (str[length] != '\0') {
        push(&stack, str[length]);
        length++;
    }
    for (int i = 0; i < length; i++) {
        str[i] = pop(&stack);
    }
}

int main() {
    srand(time(0));
    int n = rand() % 10 + 1;
    char str[MAX];
    for (int i = 0; i < n; i++) {
        str[i] = 'A' + rand() % 26;
    }
    str[n] = '\0';
    printf("Original String: %s\n", str);
    reverseString(str);
    printf("Reversed String: %s\n", str);
    return 0;
}