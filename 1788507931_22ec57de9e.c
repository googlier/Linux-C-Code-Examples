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

Stack *createStack() {
    Stack *s = (Stack *)malloc(sizeof(Stack));
    s->top = NULL;
    return s;
}

int isEmpty(Stack *s) {
    return s->top == NULL;
}

void push(Stack *s, int data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = s->top;
    s->top = newNode;
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return -1;
    }
    Node *temp = s->top;
    int data = temp->data;
    s->top = s->top->next;
    free(temp);
    return data;
}

int peek(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return -1;
    }
    return s->top->data;
}

int main() {
    srand(time(0));
    int n = rand() % 10 + 1;
    Stack *s = createStack();
    printf("Random number of elements: %d\n", n);
    for (int i = 0; i < n; i++) {
        push(s, rand() % 100);
    }
    printf("Popped elements: ");
    while (!isEmpty(s)) {
        printf("%d ", pop(s));
    }
    printf("\n");
    return 0;
}