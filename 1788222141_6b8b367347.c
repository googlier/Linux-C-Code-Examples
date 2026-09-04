#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
    struct Node *next;
} Node;

Node* createNode(int value) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = NULL;
    return newNode;
}

void insertNode(Node **head, int value) {
    Node *newNode = createNode(value);
    newNode->next = *head;
    *head = newNode;
}

int removeNode(Node **head, int value) {
    Node *temp = *head, *prev = NULL;
    if (temp != NULL && temp->value == value) {
        *head = temp->next;
        free(temp);
        return 1;
    }
    while (temp != NULL && temp->value != value) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) return 0;
    prev->next = temp->next;
    free(temp);
    return 1;
}

void printList(Node *head) {
    Node *temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->value);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    Node *head = NULL;

    for (int i = 0; i < 10; i++) {
        int value = rand() % 100;
        insertNode(&head, value);
    }

    printf("Original list:\n");
    printList(head);

    int removeValue = rand() % 100;
    if (removeNode(&head, removeValue)) {
        printf("Removed %d from the list.\n", removeValue);
    } else {
        printf("Could not find %d in the list.\n", removeValue);
    }

    printf("Updated list:\n");
    printList(head);

    return 0;
}