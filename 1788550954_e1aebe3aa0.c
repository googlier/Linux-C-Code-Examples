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
    Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    int n = rand() % 10 + 1;
    Node* head = NULL;
    for (int i = 0; i < n; i++) {
        int data = rand() % 100;
        head = createNode(data);
        head->next = head;
    }
    printf("Original List: ");
    printList(head);
    Node* reversed = reverseList(head);
    printf("Reversed List: ");
    printList(reversed);
    return 0;
}