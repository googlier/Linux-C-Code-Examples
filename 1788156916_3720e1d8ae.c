#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct Stack {
    Node *top;
} Stack;

Stack* createStack() {
    Stack *s = (Stack*)malloc(sizeof(Stack));
    s->top = NULL;
    return s;
}

int isEmpty(Stack *s) {
    return s->top == NULL;
}

void push(Stack *s, int item) {
    Node *t = (Node*)malloc(sizeof(Node));
    t->data = item;
    t->next = s->top;
    s->top = t;
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return -1;
    }
    Node *t = s->top;
    int item = t->data;
    s->top = s->top->next;
    free(t);
    return item;
}

void display(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return;
    }
    Node *t = s->top;
    while (t != NULL) {
        printf("%d ", t->data);
        t = t->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Stack *s = createStack();
    for (int i = 0; i < 10; i++) {
        push(s, rand() % MAX);
    }
    printf("Stack elements: ");
    display(s);
    printf("Popped element: %d\n", pop(s));
    printf("Remaining stack elements: ");
    display(s);
    return 0;
}