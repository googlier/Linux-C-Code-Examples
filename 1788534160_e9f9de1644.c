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
    for (int i = 0; str[i] != '\0'; i++) {
        push(&stack, str[i]);
    }
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = pop(&stack);
    }
}

int main() {
    srand(time(0));
    int size = rand() % 10 + 1;
    char* str = (char*)malloc((size + 1) * sizeof(char));
    for (int i = 0; i < size; i++) {
        str[i] = 'a' + rand() % 26;
    }
    str[size] = '\0';
    printf("Original string: %s\n", str);
    reverseString(str);
    printf("Reversed string: %s\n", str);
    free(str);
    return 0;
}