#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int value;
} Item;

typedef struct Node {
    Item item;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initLinkedList(LinkedList* list) {
    list->head = NULL;
}

void insertItem(LinkedList* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->item = item;
    newNode->next = list->head;
    list->head = newNode;
}

Item* searchItem(LinkedList* list, int value) {
    Node* current = list->head;
    while (current != NULL) {
        if (current->item.value == value) {
            return &current->item;
        }
        current = current->next;
    }
    return NULL;
}

void deleteItem(LinkedList* list, int value) {
    Node* current = list->head;
    Node* previous = NULL;
    while (current != NULL) {
        if (current->item.value == value) {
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
    srand(time(NULL));
    LinkedList list;
    initLinkedList(&list);

    for (int i = 0; i < MAX; i++) {
        Item item;
        item.value = rand() % 100;
        insertItem(&list, item);
    }

    int searchValue = rand() % 100;
    Item* foundItem = searchItem(&list, searchValue);
    if (foundItem != NULL) {
        printf("Item found: %d\n", foundItem->value);
    } else {
        printf("Item not found\n");
    }

    deleteItem(&list, searchValue);

    foundItem = searchItem(&list, searchValue);
    if (foundItem != NULL) {
        printf("Item found: %d\n", foundItem->value);
    } else {
        printf("Item not found\n");
    }

    freeLinkedList(&list);

    return 0;
}