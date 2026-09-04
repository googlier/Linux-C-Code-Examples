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

Node* append(Node* head, int data) {
    if (head == NULL) return createNode(data);
    Node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = createNode(data);
    return head;
}

Node* deleteNode(Node* head, int key) {
    Node* temp = head;
    Node* prev = NULL;
    if (temp != NULL && temp->data == key) {
        head = temp->next;
        free(temp);
        return head;
    }
    while (temp != NULL && temp->data != key) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) return head;
    prev->next = temp->next;
    free(temp);
    return head;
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
    Node* head = NULL;
    for (int i = 0; i < MAX_SIZE; i++) {
        head = append(head, rand() % 100);
    }
    printf("Original List: ");
    printList(head);
    printf("List after deleting random elements: ");
    Node* current = head;
    while (current != NULL) {
        Node* next = current->next;
        if (rand() % 2 == 0) {
            head = deleteNode(head, current->data);
        }
        current = next;
    }
    printList(head);
    return 0;
}