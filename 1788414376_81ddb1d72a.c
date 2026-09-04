#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100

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

Node* sortList(Node* head) {
    if (head == NULL || head->next == NULL) {
        return head;
    }
    Node* sorted = NULL;
    Node* current = head;
    while (current != NULL) {
        Node* next = current->next;
        if (sorted == NULL || current->data <= sorted->data) {
            current->next = sorted;
            sorted = current;
        } else {
            Node* temp = sorted;
            while (temp->next != NULL && temp->next->data < current->data) {
                temp = temp->next;
            }
            current->next = temp->next;
            temp->next = current;
        }
        current = next;
    }
    return sorted;
}

void printList(Node* head) {
    while (head != NULL) {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Node* head = NULL;
    for (int i = 0; i < MAX; i++) {
        int data = rand() % 100;
        head = insertAtEnd(head, data);
    }
    printf("Original List: ");
    printList(head);
    head = sortList(head);
    printf("Sorted List: ");
    printList(head);
    return 0;
}