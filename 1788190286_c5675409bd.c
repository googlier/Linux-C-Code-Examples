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

void insertNode(Node** head, int data) {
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

int searchNode(Node* head, int data) {
    Node* temp = head;
    while (temp != NULL) {
        if (temp->data == data) {
            return 1;
        }
        temp = temp->next;
    }
    return 0;
}

int main() {
    srand(time(NULL));
    Node* head = NULL;
    int n = rand() % 10 + 1;

    for (int i = 0; i < n; i++) {
        insertNode(&head, rand() % 100);
    }

    int search = rand() % 100;
    if (searchNode(head, search)) {
        printf("Element %d found in the list\n", search);
    } else {
        printf("Element %d not found in the list\n", search);
    }

    return 0;
}