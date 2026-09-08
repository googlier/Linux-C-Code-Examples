#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct LinkedList {
    Node *head;
} LinkedList;

Node* createNode(int data) {
    Node *newNode = (Node*) malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

LinkedList* createLinkedList() {
    LinkedList *list = (LinkedList*) malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
}

void insertAtHead(LinkedList *list, int data) {
    Node *newNode = createNode(data);
    newNode->next = list->head;
    list->head = newNode;
}

int search(LinkedList *list, int key) {
    Node *current = list->head;
    while (current != NULL) {
        if (current->data == key) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

void freeList(LinkedList *list) {
    Node *current = list->head;
    Node *next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    free(list);
}

int main() {
    srand(time(NULL));
    LinkedList *list = createLinkedList();
    for (int i = 0; i < 10; i++) {
        insertAtHead(list, rand() % 100);
    }
    int key = rand() % 100;
    if (search(list, key)) {
        printf("Key %d found in the list\n", key);
    } else {
        printf("Key %d not found in the list\n", key);
    }
    freeList(list);
    return 0;
}