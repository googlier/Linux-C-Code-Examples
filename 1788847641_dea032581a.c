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

Node* insertNode(Node* head, int data) {
    Node* newNode = createNode(data);
    newNode->next = head;
    return newNode;
}

Node* deleteNode(Node* head, int data) {
    if (head == NULL) return head;
    if (head->data == data) {
        Node* temp = head;
        head = head->next;
        free(temp);
        return head;
    }
    Node* current = head;
    while (current->next != NULL && current->next->data != data) {
        current = current->next;
    }
    if (current->next != NULL) {
        Node* temp = current->next;
        current->next = temp->next;
        free(temp);
    }
    return head;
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
    srand(time(0));
    int size = rand() % MAX_SIZE + 1;
    Node* head = NULL;
    for (int i = 0; i < size; i++) {
        int data = rand() % 100;
        head = insertNode(head, data);
    }
    printf("Original List:\n");
    printList(head);
    int dataToDelete = rand() % 100;
    head = deleteNode(head, dataToDelete);
    printf("List after deleting %d:\n", dataToDelete);
    printList(head);
    return 0;
}