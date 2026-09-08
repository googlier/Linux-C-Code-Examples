#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node* createNode(int data) {
    Node *newNode = (Node*) malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

Node* append(Node *head, int data) {
    Node *newNode = createNode(data);
    if (head == NULL) {
        return newNode;
    }
    Node *temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
    return head;
}

Node* deleteNode(Node *head, int key) {
    if (head == NULL) {
        return head;
    }
    if (head->data == key) {
        Node *temp = head;
        head = head->next;
        free(temp);
        return head;
    }
    Node *temp = head;
    while (temp->next != NULL && temp->next->data != key) {
        temp = temp->next;
    }
    if (temp->next != NULL) {
        Node *temp2 = temp->next;
        temp->next = temp2->next;
        free(temp2);
    }
    return head;
}

void printList(Node *head) {
    Node *temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

Node* reverseList(Node *head) {
    Node *prev = NULL, *next = NULL;
    while (head != NULL) {
        next = head->next;
        head->next = prev;
        prev = head;
        head = next;
    }
    return prev;
}

int main() {
    srand(time(0));
    int n = rand() % MAX + 1;
    Node *head = NULL;
    for (int i = 0; i < n; i++) {
        head = append(head, rand() % 100);
    }
    printf("Original list: ");
    printList(head);
    int key = rand() % 100;
    printf("Deleting node with key %d: ", key);
    head = deleteNode(head, key);
    printList(head);
    printf("Reversed list: ");
    head = reverseList(head);
    printList(head);
    return 0;
}