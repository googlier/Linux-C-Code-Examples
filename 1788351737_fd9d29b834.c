#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Data;

typedef struct Node {
    Data data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initialize(LinkedList* list) {
    list->head = NULL;
}

void insert(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.value = value;
    newNode->next = list->head;
    list->head = newNode;
}

int search(LinkedList* list, int value) {
    Node* current = list->head;
    while (current != NULL) {
        if (current->data.value == value) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

void freeList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        Node* next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
}

int main() {
    LinkedList list;
    initialize(&list);

    insert(&list, 5);
    insert(&list, 3);
    insert(&list, 7);

    if (search(&list, 3)) {
        printf("Value found\n");
    } else {
        printf("Value not found\n");
    }

    freeList(&list);

    return 0;
}