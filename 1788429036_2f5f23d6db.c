#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct LinkedList {
    Node* head;
} LinkedList;

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void insertAtBeginning(LinkedList* list, int data) {
    Node* newNode = createNode(data);
    newNode->next = list->head;
    list->head = newNode;
}

int searchLinkedList(LinkedList* list, int key) {
    Node* current = list->head;
    while (current != NULL) {
        if (current->data == key) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

void freeLinkedList(LinkedList* list) {
    Node* current = list->head;
    Node* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
}

int main() {
    LinkedList list;
    list.head = NULL;

    insertAtBeginning(&list, 3);
    insertAtBeginning(&list, 2);
    insertAtBeginning(&list, 1);

    int searchKey = 2;
    if (searchLinkedList(&list, searchKey)) {
        printf("Key %d found in the linked list\n", searchKey);
    } else {
        printf("Key %d not found in the linked list\n", searchKey);
    }

    freeLinkedList(&list);

    return 0;
}