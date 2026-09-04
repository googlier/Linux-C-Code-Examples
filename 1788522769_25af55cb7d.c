#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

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

Node* insertAtEnd(Node* head, int data) {
    Node* newNode = createNode(data);
    if (head == NULL) {
        return newNode;
    }
    Node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
    return head;
}

void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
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

    // Implementing Singleton Design Pattern to ensure only one instance of a list manager
    static Node* singletonHead = NULL;
    if (singletonHead == NULL) {
        singletonHead = head;
    }

    printf("Singleton List: ");
    printList(singletonHead);

    return 0;
}