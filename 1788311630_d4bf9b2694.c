#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} Stack;

void push(Stack* stack, int item) {
    Node* temp = (Node*)malloc(sizeof(Node));
    temp->data = item;
    temp->next = stack->head;
    stack->head = temp;
}

int pop(Stack* stack) {
    if (stack->head == NULL) {
        printf("Stack is empty\n");
        return -1;
    }
    Node* temp = stack->head;
    int popped = temp->data;
    stack->head = temp->next;
    free(temp);
    return popped;
}

int is_empty(Stack* stack) {
    return stack->head == NULL;
}

int main() {
    Stack stack;
    stack.head = NULL;

    srand(time(0));
    for (int i = 0; i < MAX; i++) {
        push(&stack, rand() % 100);
    }

    while (!is_empty(&stack)) {
        printf("%d ", pop(&stack));
    }

    return 0;
}