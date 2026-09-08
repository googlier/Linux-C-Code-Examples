#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void insertNode(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
}

int searchNode(LinkedList* list, int value) {
    Node* current = list->head;
    int pos = 0;
    while (current != NULL) {
        if (current->data == value) {
            return pos;
        }
        current = current->next;
        pos++;
    }
    return -1;
}

void freeList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        Node* temp = current;
        current = current->next;
        free(temp);
    }
    list->head = NULL;
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < SIZE; i++) {
        insertNode(&list, rand() % 100);
    }

    int searchValue = rand() % 100;
    int pos = searchNode(&list, searchValue);
    if (pos != -1) {
        printf("Value %d found at position %d\n", searchValue, pos);
    } else {
        printf("Value %d not found\n", searchValue);
    }

    freeList(&list);
    return 0;
}