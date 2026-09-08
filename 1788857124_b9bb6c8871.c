#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

void insert(LinkedList *list, int value) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
}

int search(LinkedList *list, int value) {
    Node *current = list->head;
    while (current != NULL) {
        if (current->data == value) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

void freeList(LinkedList *list) {
    Node *current = list->head;
    Node *next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
}

int main() {
    srand(time(NULL));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        insert(&list, rand() % 1000);
    }

    int searchValue = rand() % 1000;
    if (search(&list, searchValue)) {
        printf("Value %d found in the list\n", searchValue);
    } else {
        printf("Value %d not found in the list\n", searchValue);
    }

    freeList(&list);

    return 0;
}