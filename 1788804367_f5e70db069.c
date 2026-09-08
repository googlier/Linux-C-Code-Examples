#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initLinkedList(LinkedList* list) {
    list->head = NULL;
}

void appendNode(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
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

int searchNode(LinkedList* list, int value) {
    Node* temp = list->head;
    while (temp != NULL) {
        if (temp->value == value) {
            return 1;
        }
        temp = temp->next;
    }
    return 0;
}

void deleteNode(LinkedList* list, int value) {
    Node* temp = list->head;
    Node* prev = NULL;

    while (temp != NULL && temp->value != value) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        return;
    }

    if (prev == NULL) {
        list->head = temp->next;
    } else {
        prev->next = temp->next;
    }

    free(temp);
}

int main() {
    LinkedList list;
    initLinkedList(&list);

    appendNode(&list, 10);
    appendNode(&list, 20);
    appendNode(&list, 30);

    if (searchNode(&list, 20)) {
        printf("Node 20 found\n");
    } else {
        printf("Node 20 not found\n");
    }

    deleteNode(&list, 20);

    if (searchNode(&list, 20)) {
        printf("Node 20 found\n");
    } else {
        printf("Node 20 not found\n");
    }

    return 0;
}