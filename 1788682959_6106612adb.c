#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct LinkedList {
    Node *head;
} LinkedList;

void insert(LinkedList *list, int data) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

int search(LinkedList *list, int key) {
    Node *current = list->head;
    while (current != NULL) {
        if (current->data == key) {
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
    srand(time(0));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < 10; i++) {
        insert(&list, rand() % 100);
    }

    int searchKey = rand() % 100;
    if (search(&list, searchKey)) {
        printf("Key %d found in the list\n", searchKey);
    } else {
        printf("Key %d not found in the list\n", searchKey);
    }

    freeList(&list);
    return 0;
}