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

void push(Node** head_ref, int data) {
    Node* newNode = createNode(data);
    newNode->next = (*head_ref);
    (*head_ref) = newNode;
}

void printList(Node* node) {
    while (node != NULL) {
        printf("%d ", node->data);
        node = node->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Node* head = NULL;
    int n = rand() % 10 + 1;

    for (int i = 0; i < n; i++) {
        push(&head, rand() % 100);
    }

    printList(head);

    return 0;
}