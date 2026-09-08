#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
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
        Node* temp = list->head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void removeNode(LinkedList* list, int data) {
    Node* current = list->head;
    Node* previous = NULL;
    while (current != NULL) {
        if (current->data == data) {
            if (previous == NULL) {
                list->head = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }
}

int searchNode(LinkedList* list, int data) {
    Node* current = list->head;
    while (current != NULL) {
        if (current->data == data) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);
    int data = rand() % 100;
    appendNode(&list, data);
    printf("Added: %d\n", data);
    if (searchNode(&list, data)) {
        printf("Found: %d\n", data);
    } else {
        printf("Not Found: %d\n", data);
    }
    removeNode(&list, data);
    if (searchNode(&list, data)) {
        printf("Found: %d\n", data);
    } else {
        printf("Not Found: %d\n", data);
    }
    return 0;
}