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

Node* reverseList(Node* head) {
    Node* prev = NULL;
    Node* current = head;
    Node* next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    return prev;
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
    int n = rand() % 10 + 1;
    Node* head = createNode(rand() % 100);
    Node* current = head;
    for (int i = 1; i < n; i++) {
        current->next = createNode(rand() % 100);
        current = current->next;
    }
    printf("Original list: ");
    printList(head);
    Node* reversedHead = reverseList(head);
    printf("Reversed list: ");
    printList(reversedHead);
    return 0;
}