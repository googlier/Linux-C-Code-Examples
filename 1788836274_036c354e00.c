#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

void initLinkedList(LinkedList* list) {
    list->head = NULL;
}

void insertAtHead(LinkedList* list, Data data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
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
    initLinkedList(&list);

    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        Data data = {rand() % 100};
        insertAtHead(&list, data);
    }

    int searchValue = rand() % 100;
    if (search(&list, searchValue)) {
        printf("Value %d found in the list\n", searchValue);
    } else {
        printf("Value %d not found in the list\n", searchValue);
    }

    freeLinkedList(&list);

    return 0;
}