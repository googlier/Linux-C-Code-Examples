#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

Node* insertAtEnd(Node* head, int data) {
    if (head == NULL) {
        return createNode(data);
    }
    Node* current = head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = createNode(data);
    return head;
}

void printList(Node* head) {
    Node* current = head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    Node* head = NULL;

    for (int i = 0; i < SIZE; i++) {
        int randomData = rand() % 100;
        head = insertAtEnd(head, randomData);
    }

    printf("Original List: ");
    printList(head);

    // Using Strategy Pattern
    typedef void (*Strategy)(Node* head);
    Strategy strategies[] = {
        (Strategy)printList
    };

    int choice = rand() % 1;
    strategies[choice](head);

    return 0;
}