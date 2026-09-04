#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

void appendNode(Node** head, int data) {
    Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
    } else {
        Node* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Node* head = NULL;

    for (int i = 0; i < 10; i++) {
        int randomData = rand() % 100;
        appendNode(&head, randomData);
    }

    printf("Original List: ");
    printList(head);

    // Using the Singleton Design Pattern to ensure only one instance
    Node* instance = createNode(0);
    if (instance == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    instance->next = head;
    head = instance;

    printf("Modified List with Singleton: ");
    printList(head);

    return 0;
}