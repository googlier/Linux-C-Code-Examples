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

Node* insertNode(Node* head, int data) {
    if (head == NULL) {
        return createNode(data);
    }
    head->next = insertNode(head->next, data);
    return head;
}

Node* deleteNode(Node* head, int key) {
    if (head == NULL) {
        return head;
    }
    if (head->data == key) {
        Node* temp = head;
        head = head->next;
        free(temp);
        return head;
    }
    head->next = deleteNode(head->next, key);
    return head;
}

void printList(Node* head) {
    Node* current = head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Node* head = NULL;

    for (int i = 0; i < SIZE; i++) {
        int randomNum = rand() % 100;
        head = insertNode(head, randomNum);
    }

    printf("Original list: ");
    printList(head);

    int key = rand() % 100;
    printf("Deleting %d from the list\n", key);
    head = deleteNode(head, key);

    printf("Updated list: ");
    printList(head);

    return 0;
}