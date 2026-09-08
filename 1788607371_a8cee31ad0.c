#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void push(Node** head, int data) {
    Node* newNode = createNode(data);
    newNode->next = *head;
    *head = newNode;
}

int pop(Node** head) {
    if (*head == NULL) {
        return -1; // Error: Stack is empty
    }
    Node* temp = *head;
    int poppedData = temp->data;
    *head = temp->next;
    free(temp);
    return poppedData;
}

int isEmpty(Node* head) {
    return (head == NULL);
}

int main() {
    Node* stack = NULL;
    push(&stack, 10);
    push(&stack, 20);
    push(&stack, 30);

    printf("Popped: %d\n", pop(&stack));
    printf("Popped: %d\n", pop(&stack));
    printf("Is stack empty? %d\n", isEmpty(stack));

    return 0;
}