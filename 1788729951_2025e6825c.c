#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} List;

void initList(List* list) {
    list->head = NULL;
}

void append(List* list, int data) {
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

int removeElement(List* list, int key) {
    Node* current = list->head;
    Node* previous = NULL;
    while (current != NULL && current->data != key) {
        previous = current;
        current = current->next;
    }
    if (current == NULL) {
        return 0;
    }
    if (previous == NULL) {
        list->head = current->next;
    } else {
        previous->next = current->next;
    }
    free(current);
    return 1;
}

void printList(List* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    List list;
    initList(&list);
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        append(&list, rand() % 100);
    }
    printf("Original list: ");
    printList(&list);
    int keyToRemove = rand() % 100;
    if (removeElement(&list, keyToRemove)) {
        printf("Removed %d from list\n", keyToRemove);
    } else {
        printf("Element %d not found in list\n", keyToRemove);
    }
    printf("Updated list: ");
    printList(&list);
    return 0;
}