#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} Stack;

void initStack(Stack *stack) {
    stack->head = NULL;
}

int isEmpty(Stack *stack) {
    return stack->head == NULL;
}

void push(Stack *stack, int data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = stack->head;
    stack->head = newNode;
}

int pop(Stack *stack) {
    if (isEmpty(stack)) {
        fprintf(stderr, "Stack underflow\n");
        exit(1);
    }
    Node *temp = stack->head;
    int popped = temp->data;
    stack->head = temp->next;
    free(temp);
    return popped;
}

int peek(Stack *stack) {
    if (isEmpty(stack)) {
        fprintf(stderr, "Stack is empty\n");
        exit(1);
    }
    return stack->head->data;
}

int main() {
    srand(time(NULL));
    Stack stack;
    initStack(&stack);

    int numElements = rand() % MAX_NUM + 1;
    printf("Number of elements in stack: %d\n", numElements);

    for (int i = 0; i < numElements; i++) {
        int num = rand() % MAX_NUM;
        printf("Pushing %d onto stack\n", num);
        push(&stack, num);
    }

    printf("Popping elements from stack:\n");
    while (!isEmpty(&stack)) {
        printf("%d\n", pop(&stack));
    }

    return 0;
}