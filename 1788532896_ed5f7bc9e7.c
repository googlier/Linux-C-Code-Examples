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

void insertNode(Node** head, int data) {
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

Node* mergeLists(Node* first, Node* second) {
    if (first == NULL) return second;
    if (second == NULL) return first;
    if (first->data < second->data) {
        first->next = mergeLists(first->next, second);
        return first;
    } else {
        second->next = mergeLists(first, second->next);
        return second;
    }
}

Node* sortList(Node* head) {
    if (head == NULL || head->next == NULL) return head;
    Node* slow = head, *fast = head, *prev = NULL;
    while (fast != NULL && fast->next != NULL) {
        prev = slow;
        slow = slow->next;
        fast = fast->next->next;
    }
    prev->next = NULL;
    Node* first = sortList(head);
    Node* second = sortList(slow);
    return mergeLists(first, second);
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
    srand(time(NULL));
    Node* head = NULL;
    for (int i = 0; i < 10; i++) {
        insertNode(&head, rand() % MAX);
    }
    printf("Original List: ");
    printList(head);
    head = sortList(head);
    printf("Sorted List: ");
    printList(head);
    return 0;
}