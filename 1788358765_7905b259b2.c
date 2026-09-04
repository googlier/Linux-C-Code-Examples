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
        fprintf(stderr, "Stack is empty\n");
        exit(1);
    }
    Node* temp = stack->top;
    int item = temp->data;
    stack->top = temp->next;
    free(temp);
    return item;
}

int peek(Stack* stack) {
    if (isEmpty(stack)) {
        fprintf(stderr, "Stack is empty\n");
        exit(1);
    }
    return stack->top->data;
}

void reverseStack(Stack* stack) {
    Stack* tempStack = createStack();
    while (!isEmpty(stack)) {
        push(tempStack, pop(stack));
    }
    while (!isEmpty(tempStack)) {
        push(stack, pop(tempStack));
    }
}

int main() {
    srand(time(NULL));
    Stack* stack = createStack();
    int size = rand() % 10 + 1;

    for (int i = 0; i < size; i++) {
        push(stack, rand() % 100);
    }

    printf("Original Stack: ");
    Stack* tempStack = createStack();
    while (!isEmpty(stack)) {
        int item = pop(stack);
        printf("%d ", item);
        push(tempStack, item);
    }
    printf("\n");

    reverseStack(tempStack);

    printf("Reversed Stack: ");
    while (!isEmpty(tempStack)) {
        printf("%d ", pop(tempStack));
    }
    printf("\n");

    return 0;
}