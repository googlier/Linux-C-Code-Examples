#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct LinkedList {
    Node *head;
} LinkedList;

Node* createNode(int data) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

LinkedList* createLinkedList() {
    LinkedList *list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
}

void insertAtBeginning(LinkedList *list, int data) {
    Node *newNode = createNode(data);
    newNode->next = list->head;
    list->head = newNode;
}

void insertAtEnd(LinkedList *list, int data) {
    Node *newNode = createNode(data);
    if (list->head == NULL) {
        list->head = newNode;
        return;
    }
    Node *temp = list->head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

void displayList(LinkedList *list) {
    Node *temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void deleteNode(LinkedList *list, int key) {
    Node *temp = list->head, *prev = NULL;
    if (temp != NULL && temp->data == key) {
        list->head = temp->next;
        free(temp);
        return;
    }
    while (temp != NULL && temp->data != key) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) return;
    prev->next = temp->next;
    free(temp);
}

int main() {
    srand(time(0));
    LinkedList *list = createLinkedList();
    for (int i = 0; i < SIZE; i++) {
        insertAtEnd(list, rand() % 100);
    }
    printf("Original List:\n");
    displayList(list);
    deleteNode(list, rand() % 100);
    printf("List after deletion:\n");
    displayList(list);
    return 0;
}