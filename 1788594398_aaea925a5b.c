#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct node {
    int data;
    struct node *next;
} Node;

typedef struct {
    Node *head;
} Stack;

void init(Stack *s) {
    s->head = NULL;
}

void push(Stack *s, int data) {
    Node *new_node = (Node*)malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = s->head;
    s->head = new_node;
}

int pop(Stack *s) {
    if (s->head == NULL) {
        printf("Stack is empty\n");
        return -1;
    }
    Node *temp = s->head;
    int data = temp->data;
    s->head = s->head->next;
    free(temp);
    return data;
}

int main() {
    Stack stack;
    init(&stack);
    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        int num = rand() % MAX;
        push(&stack, num);
    }
    printf("Popped elements: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", pop(&stack));
    }
    printf("\n");
    return 0;
}