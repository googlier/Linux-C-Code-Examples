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

void initStack(Stack *s) {
    s->top = NULL;
}

int isEmpty(Stack *s) {
    return (s->top == NULL);
}

void push(Stack *s, int value) {
    Node *newNode = (Node*) malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = s->top;
    s->top = newNode;
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return -1;
    }
    Node *temp = s->top;
    int value = temp->data;
    s->top = s->top->next;
    free(temp);
    return value;
}

void printStack(Stack *s) {
    Node *temp = s->top;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Stack s;
    initStack(&s);

    for (int i = 0; i < 5; i++) {
        push(&s, rand() % 100);
    }

    printf("Stack elements: ");
    printStack(&s);

    for (int i = 0; i < 3; i++) {
        printf("Popped element: %d\n", pop(&s));
    }

    printf("Remaining stack elements: ");
    printStack(&s);

    return 0;
}