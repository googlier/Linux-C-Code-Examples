#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int value;
} Node;

typedef struct Node* NodePtr;

NodePtr createNode(int value) {
    NodePtr newNode = (NodePtr)malloc(sizeof(Node));
    newNode->value = value;
    return newNode;
}

void insertNode(NodePtr *head, int value) {
    NodePtr newNode = createNode(value);
    newNode->next = *head;
    *head = newNode;
}

void printList(NodePtr head) {
    NodePtr current = head;
    while (current != NULL) {
        printf("%d -> ", current->value);
        current = current->next;
    }
    printf("NULL\n");
}

NodePtr reverseList(NodePtr head) {
    NodePtr prev = NULL;
    NodePtr current = head;
    NodePtr next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    return prev;
}

int main() {
    srand(time(NULL));
    NodePtr head = NULL;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        int randomValue = rand() % 1000;
        insertNode(&head, randomValue);
    }
    printf("Original List:\n");
    printList(head);
    NodePtr reversedHead = reverseList(head);
    printf("Reversed List:\n");
    printList(reversedHead);
    return 0;
}