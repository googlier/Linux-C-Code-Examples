#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a structure for a singly linked list node
typedef struct Node {
    int data;
    struct Node* next;
} Node;

// Define a function to insert a node at the beginning of the linked list
void insertAtBeginning(Node** head, int newData) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = newData;
    newNode->next = *head;
    *head = newNode;
}

// Define a function to delete a node with a given key from the linked list
void deleteNode(Node** head, int key) {
    Node* temp = *head;
    Node* prev = NULL;

    if (temp != NULL && temp->data == key) {
        *head = temp->next;
        free(temp);
        return;
    }

    while (temp != NULL && temp->data != key) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) return;

    prev->next = temp->next;
    free(temp);
}

// Define a function to search for a node with a given key in the linked list
int searchNode(Node* head, int key) {
    Node* temp = head;
    while (temp != NULL) {
        if (temp->data == key) {
            return 1;
        }
        temp = temp->next;
    }
    return 0;
}

int main() {
    srand(time(0));
    Node* head = NULL;
    int key = rand() % 100;
    insertAtBeginning(&head, key);
    printf("Node with key %d inserted\n", key);
    deleteNode(&head, key);
    printf("Node with key %d deleted\n", key);
    if (searchNode(head, key) == 1) {
        printf("Node with key %d found\n", key);
    } else {
        printf("Node with key %d not found\n", key);
    }
    return 0;
}