#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 50

typedef struct {
    char name[MAX_LENGTH];
    int value;
} Item;

typedef struct Node {
    Item item;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    int size;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
    list->size = 0;
}

void insert(LinkedList* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->item = item;
    newNode->next = list->head;
    list->head = newNode;
    list->size++;
}

Item remove(LinkedList* list, int index) {
    if (index < 0 || index >= list->size) {
        exit(1);
    }
    Node* current = list->head;
    Node* previous = NULL;
    for (int i = 0; i < index; i++) {
        previous = current;
        current = current->next;
    }
    if (previous == NULL) {
        list->head = current->next;
    } else {
        previous->next = current->next;
    }
    Item removedItem = current->item;
    free(current);
    list->size--;
    return removedItem;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("Name: %s, Value: %d\n", current->item.name, current->item.value);
        current = current->next;
    }
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 5; i++) {
        Item item;
        snprintf(item.name, MAX_LENGTH, "Item%d", i);
        item.value = rand() % 100;
        insert(&list, item);
    }

    printList(&list);

    Item removedItem = remove(&list, 2);
    printf("Removed Item: Name: %s, Value: %d\n", removedItem.name, removedItem.value);

    printList(&list);

    return 0;
}