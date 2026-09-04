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

LinkedList* createLinkedList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
}

void insertNode(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

int searchNode(LinkedList* list, int data) {
    Node* current = list->head;
    int position = 0;
    while (current != NULL) {
        if (current->data == data) {
            return position;
        }
        current = current->next;
        position++;
    }
    return -1;
}

void freeLinkedList(LinkedList* list) {
    Node* current = list->head;
    Node* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    free(list);
}

int main() {
    srand(time(0));
    LinkedList* list = createLinkedList();

    for (int i = 0; i < 10; i++) {
        insertNode(list, rand() % 100);
    }

    int searchValue = rand() % 100;
    int position = searchNode(list, searchValue);

    if (position != -1) {
        printf("Value %d found at position %d\n", searchValue, position);
    } else {
        printf("Value %d not found in the list\n", searchValue);
    }

    freeLinkedList(list);

    return 0;
}