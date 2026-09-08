#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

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
    int data = temp->data;
    *head = temp->next;
    free(temp);
    return data;
}

int main() {
    srand(time(NULL));
    Node* stack = NULL;

    // Push random numbers onto stack
    for (int i = 0; i < 5; i++) {
        push(&stack, rand() % MAX);
    }

    // Pop numbers from stack
    printf("Popped elements: ");
    while (stack != NULL) {
        printf("%d ", pop(&stack));
    }
    printf("\n");

    return 0;
}