#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct LinkedList {
    Node* head;
} LinkedList;

void initLinkedList(LinkedList* list) {
    list->head = NULL;
}

void appendNode(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node* temp = list->head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

Node* findNode(LinkedList* list, int data) {
    Node* temp = list->head;
    while (temp != NULL) {
        if (temp->data == data) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

void deleteNode(LinkedList* list, int data) {
    Node* temp = list->head;
    Node* prev = NULL;

    if (temp != NULL && temp->data == data) {
        list->head = temp->next;
        free(temp);
        return;
    }

    while (temp != NULL && temp->data != data) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        return;
    }

    prev->next = temp->next;
    free(temp);
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    initLinkedList(&list);

    for (int i = 0; i < 10; i++) {
        appendNode(&list, rand() % 100);
    }

    printf("Original List: ");
    printList(&list);

    int searchValue = rand() % 100;
    Node* foundNode = findNode(&list, searchValue);
    if (foundNode != NULL) {
        printf("Node with value %d found\n", searchValue);
    } else {
        printf("Node with value %d not found\n", searchValue);
    }

    deleteNode(&list, searchValue);
    printf("List after deleting node with value %d: ", searchValue);
    printList(&list);

    return 0;
}