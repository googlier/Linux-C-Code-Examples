#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct ListNode {
    int val;
    struct ListNode *next;
} ListNode;

typedef struct {
    ListNode *head;
} Stack;

void initStack(Stack *s) {
    s->head = NULL;
}

void push(Stack *s, int val) {
    ListNode *newNode = (ListNode *)malloc(sizeof(ListNode));
    newNode->val = val;
    newNode->next = s->head;
    s->head = newNode;
}

int pop(Stack *s) {
    if (s->head == NULL) {
        printf("Stack is empty\n");
        return -1;
    }
    int val = s->head->val;
    ListNode *temp = s->head;
    s->head = s->head->next;
    free(temp);
    return val;
}

int isEmpty(Stack *s) {
    return s->head == NULL;
}

void deleteStack(Stack *s) {
    while (!isEmpty(s)) {
        pop(s);
    }
}

int main() {
    Stack s;
    initStack(&s);

    srand(time(0));
    for (int i = 0; i < 10; i++) {
        push(&s, rand() % 100);
    }

    while (!isEmpty(&s)) {
        printf("%d ", pop(&s));
    }

    deleteStack(&s);

    return 0;
}