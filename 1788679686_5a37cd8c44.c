#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void push(Node** head, int data) {
    Node* newNode = createNode(data);
    newNode->next = *head;
    *head = newNode;
}

int getNthFromLast(Node* head, int n) {
    Node* mainPtr = head;
    Node* refPtr = head;
    int count = 0;

    while (count < n) {
        if (refPtr == NULL) {
            return -1;
        }
        refPtr = refPtr->next;
        count++;
    }

    while (refPtr != NULL) {
        mainPtr = mainPtr->next;
        refPtr = refPtr->next;
    }

    return mainPtr->data;
}

int main() {
    srand(time(0));
    int n = rand() % 10 + 1;

    Node* head = NULL;
    for (int i = 0; i < 10; i++) {
        push(&head, rand() % 100);
    }

    int nthNode = getNthFromLast(head, n);
    printf("Nth node from last: %d\n", nthNode);

    return 0;
}