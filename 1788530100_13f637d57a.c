#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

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

Node* addNode(Node* head, int data) {
    if (head == NULL) return createNode(data);
    Node* temp = head;
    while (temp->next != NULL) temp = temp->next;
    temp->next = createNode(data);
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

Node* insertAtPosition(Node* head, int data, int pos) {
    if (pos == 0) return createNode(data);
    Node* temp = head;
    for (int i = 0; i < pos - 1 && temp != NULL; i++) temp = temp->next;
    if (temp == NULL) return head;
    Node* newNode = createNode(data);
    newNode->next = temp->next;
    temp->next = newNode;
    return head;
}

int main() {
    srand(time(0));
    int n = rand() % MAX + 1;
    Node* head = NULL;
    for (int i = 0; i < n; i++) {
        head = addNode(head, rand() % 100 + 1);
    }
    printf("Original List: ");
    printList(head);
    int data = rand() % 100 + 1;
    int pos = rand() % (n + 1);
    head = insertAtPosition(head, data, pos);
    printf("List after inserting %d at position %d: ", data, pos);
    printList(head);
    return 0;
}