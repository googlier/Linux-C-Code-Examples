#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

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

void insert(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

int search(LinkedList* list, int data) {
    Node* current = list->head;
    while (current != NULL) {
        if (current->data == data) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

void delete(LinkedList* list, int data) {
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

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(NULL));

    LinkedList list;
    initList(&list);

    for (int i = 0; i < MAX_SIZE; i++) {
        insert(&list, rand() % 100);
    }

    printf("Initial list:\n");
    printList(&list);

    int searchValue = rand() % 100;
    printf("Searching for %d: %s\n", searchValue, search(&list, searchValue) ? "Found" : "Not Found");

    int deleteValue = rand() % 100;
    printf("Deleting %d\n", deleteValue);
    delete(&list, deleteValue);

    printf("List after deletion:\n");
    printList(&list);

    return 0;
}