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

void initList(LinkedList* list) {
    list->head = NULL;
}

void insertNode(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

int searchNode(LinkedList* list, int key) {
    Node* current = list->head;
    while (current != NULL) {
        if (current->data == key) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

int main() {
    LinkedList list;
    initList(&list);

    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        insertNode(&list, rand() % 100);
    }

    int searchKey = rand() % 100;
    if (searchNode(&list, searchKey)) {
        printf("Key %d found in the list\n", searchKey);
    } else {
        printf("Key %d not found in the list\n", searchKey);
    }

    return 0;
}