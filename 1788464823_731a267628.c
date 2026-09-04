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

void initList(LinkedList* list) {
    list->head = NULL;
}

void appendNode(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node* current = list->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
}

int removeNode(LinkedList* list, int key) {
    Node* current = list->head;
    Node* prev = NULL;

    if (current != NULL && current->data == key) {
        list->head = current->next;
        free(current);
        return 1;
    }

    while (current != NULL && current->data != key) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) {
        return 0;
    }

    prev->next = current->next;
    free(current);
    return 1;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    LinkedList list;
    initList(&list);

    appendNode(&list, 10);
    appendNode(&list, 20);
    appendNode(&list, 30);

    printList(&list);

    removeNode(&list, 20);

    printList(&list);

    return 0;
}