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
        return;
    }
    Node* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

int deleteNode(Node** head, int key) {
    if (*head == NULL) return 0;
    if ((*head)->data == key) {
        Node* temp = *head;
        *head = (*head)->next;
        free(temp);
        return 1;
    }
    Node* current = *head;
    while (current->next != NULL && current->next->data != key) {
        current = current->next;
    }
    if (current->next == NULL) return 0;
    Node* temp = current->next;
    current->next = temp->next;
    free(temp);
    return 1;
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
    srand(time(NULL));
    Node* head = NULL;
    for (int i = 0; i < 10; i++) {
        appendNode(&head, rand() % 100);
    }
    printList(head);
    deleteNode(&head, 50);
    printList(head);
    return 0;
}