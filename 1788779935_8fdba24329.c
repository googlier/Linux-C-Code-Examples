#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct node {
    int data;
    struct node* next;
} Node;

typedef struct stack {
    Node* top;
} Stack;

void push(Stack* s, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = s->top;
    s->top = newNode;
}

int pop(Stack* s) {
    if (s->top == NULL) {
        printf("Stack is empty\n");
        return -1;
    }
    Node* temp = s->top;
    int data = temp->data;
    s->top = temp->next;
    free(temp);
    return data;
}

void display(Stack* s) {
    if (s->top == NULL) {
        printf("Stack is empty\n");
        return;
    }
    Node* temp = s->top;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Stack s;
    s.top = NULL;

    for (int i = 0; i < MAX; i++) {
        push(&s, rand() % 100);
    }

    printf("Stack contents:\n");
    display(&s);

    printf("Popped elements:\n");
    for (int i = 0; i < MAX; i++) {
        printf("%d ", pop(&s));
    }
    printf("\n");

    return 0;
}