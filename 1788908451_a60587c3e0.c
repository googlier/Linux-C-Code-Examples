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
    int count;
} LinkedList;

void initList(LinkedList *list) {
    list->head = NULL;
    list->count = 0;
}

void insertNode(LinkedList *list, int value) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
    list->count++;
}

void removeNode(LinkedList *list, int value) {
    Node *current = list->head;
    Node *previous = NULL;
    while (current != NULL) {
        if (current->data == value) {
            if (previous == NULL) {
                list->head = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            list->count--;
            return;
        }
        previous = current;
        current = current->next;
    }
}

int searchNode(LinkedList *list, int value) {
    Node *current = list->head;
    while (current != NULL) {
        if (current->data == value) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

void printList(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        insertNode(&list, rand() % 100);
    }

    printf("List before removal:\n");
    printList(&list);

    removeNode(&list, 42);

    printf("List after removal:\n");
    printList(&list);

    int searchValue = rand() % 100;
    if (searchNode(&list, searchValue)) {
        printf("%d found in list\n", searchValue);
    } else {
        printf("%d not found in list\n", searchValue);
    }

    return 0;
}