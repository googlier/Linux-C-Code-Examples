#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct ListNode {
    int val;
    struct ListNode *next;
} ListNode;

typedef struct Stack {
    ListNode *top;
} Stack;

void initStack(Stack *s) {
    s->top = NULL;
}

int isEmpty(Stack *s) {
    return s->top == NULL;
}

void push(Stack *s, int val) {
    ListNode *newNode = (ListNode *)malloc(sizeof(ListNode));
    newNode->val = val;
    newNode->next = s->top;
    s->top = newNode;
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        return -1; // Error: Stack is empty
    }
    ListNode *temp = s->top;
    int val = temp->val;
    s->top = s->top->next;
    free(temp);
    return val;
}

int top(Stack *s) {
    if (isEmpty(s)) {
        return -1; // Error: Stack is empty
    }
    return s->top->val;
}

void deleteStack(Stack *s) {
    while (!isEmpty(s)) {
        pop(s);
    }
}

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 1;
    Stack s;
    initStack(&s);

    for (int i = 0; i < size; i++) {
        int val = rand() % 100;
        push(&s, val);
    }

    printf("Stack size: %d\n", size);
    printf("Top of the stack: %d\n", top(&s));

    deleteStack(&s);

    return 0;
}