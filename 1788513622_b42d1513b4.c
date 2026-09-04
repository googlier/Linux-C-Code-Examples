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

void insertAtEnd(Node** head, int data) {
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

void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

void shuffleList(Node** head) {
    srand(time(NULL));
    Node* current = *head;
    while (current != NULL) {
        Node* randomNode = *head;
        for (int i = 0; i < rand() % 20; i++) {
            if (randomNode->next != NULL) {
                randomNode = randomNode->next;
            }
        }
        int temp = current->data;
        current->data = randomNode->data;
        randomNode->data = temp;
        current = current->next;
    }
}

int main() {
    Node* head = NULL;
    insertAtEnd(&head, 1);
    insertAtEnd(&head, 2);
    insertAtEnd(&head, 3);
    insertAtEnd(&head, 4);
    insertAtEnd(&head, 5);

    printf("Original list: ");
    printList(head);

    shuffleList(&head);

    printf("Shuffled list: ");
    printList(head);

    return 0;
}