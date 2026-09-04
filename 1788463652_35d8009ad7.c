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
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    Node* head = NULL;

    for (int i = 0; i < 10; i++) {
        insertNode(&head, rand() % 100);
    }

    printf("Original List: \n");
    printList(head);

    // Shuffle list using Fisher-Yates algorithm
    Node* current = head;
    Node* prev = NULL;
    while (current != NULL) {
        Node* next = current->next;
        if (prev != NULL) {
            prev->next = next;
        } else {
            head = next;
        }
        current->next = prev;
        prev = current;
        current = next;
    }

    printf("Shuffled List: \n");
    printList(head);

    return 0;
}