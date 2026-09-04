#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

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
    if (head == NULL) {
        return createNode(data);
    }
    Node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = createNode(data);
    return head;
}

Node* removeDuplicates(Node* head) {
    Node* current = head;
    Node* next = NULL;

    while (current != NULL && current->next != NULL) {
        if (current->data == current->next->data) {
            next = current->next->next;
            free(current->next);
            current->next = next;
        } else {
            current = current->next;
        }
    }
    return head;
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
    srand(time(NULL));
    Node* head = NULL;

    for (int i = 0; i < SIZE; i++) {
        int random = rand() % 10;
        head = append(head, random);
    }

    printf("Original List:\n");
    printList(head);

    head = removeDuplicates(head);

    printf("List after removing duplicates:\n");
    printList(head);

    return 0;
}