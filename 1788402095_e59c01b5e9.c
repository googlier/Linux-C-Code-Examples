#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
    struct Node* next;
} Node;

Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = NULL;
    return newNode;
}

void push(Node** head, int value) {
    Node* newNode = createNode(value);
    newNode->next = *head;
    *head = newNode;
}

int pop(Node** head) {
    if (*head == NULL) {
        printf("Stack is empty\n");
        return -1;
    }
    Node* temp = *head;
    int value = temp->value;
    *head = temp->next;
    free(temp);
    return value;
}

void reverseStack(Node** head) {
    Node* prev = NULL;
    Node* current = *head;
    Node* next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    *head = prev;
}

int main() {
    srand(time(0));
    Node* stack = NULL;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        push(&stack, rand() % 100);
    }
    printf("Original Stack:\n");
    Node* temp = stack;
    while (temp != NULL) {
        printf("%d ", temp->value);
        temp = temp->next;
    }
    printf("\n");
    reverseStack(&stack);
    printf("Reversed Stack:\n");
    temp = stack;
    while (temp != NULL) {
        printf("%d ", temp->value);
        temp = temp->next;
    }
    printf("\n");
    while (stack != NULL) {
        pop(&stack);
    }
    return 0;
}