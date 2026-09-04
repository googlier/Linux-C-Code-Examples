#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct Stack {
    Node *top;
} Stack;

void push(Stack *stack, int item) {
    Node *temp = (Node*)malloc(sizeof(Node));
    temp->data = item;
    temp->next = stack->top;
    stack->top = temp;
}

int pop(Stack *stack) {
    if (stack->top == NULL) {
        printf("Stack Underflow\n");
        return -1;
    } else {
        Node *temp = stack->top;
        int item = temp->data;
        stack->top = stack->top->next;
        free(temp);
        return item;
    }
}

int isEmpty(Stack *stack) {
    return stack->top == NULL;
}

int main() {
    Stack stack;
    stack.top = NULL;

    srand(time(0));

    int n = rand() % 10 + 1;

    for (int i = 0; i < n; i++) {
        push(&stack, rand() % 100);
    }

    printf("Stack elements: ");
    while (!isEmpty(&stack)) {
        printf("%d ", pop(&stack));
    }

    return 0;
}