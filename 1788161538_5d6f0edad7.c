#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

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
    int size = rand() % MAX_SIZE + 1;
    Node* head = NULL;

    for (int i = 0; i < size; i++) {
        int data = rand() % 1000;
        insertNode(&head, data);
    }

    printf("Original List: ");
    printList(head);

    // Shuffle List
    Node* current = head;
    Node* prev = NULL;
    while (current != NULL) {
        Node* temp = current->next;
        if (prev != NULL) {
            current->next = prev->next;
        } else {
            current->next = NULL;
        }
        prev->next = current;
        current = temp;
    }

    printf("Shuffled List: ");
    printList(head);

    return 0;
}