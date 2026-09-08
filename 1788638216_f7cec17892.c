#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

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

Node* insertAtBeginning(Node* head, int data) {
    Node* newNode = createNode(data);
    newNode->next = head;
    return newNode;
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
    srand(time(NULL));
    Node* head = NULL;

    for (int i = 0; i < SIZE; i++) {
        int randomNum = rand() % 100;
        head = insertAtBeginning(head, randomNum);
    }

    printf("Linked List: ");
    printList(head);

    return 0;
}