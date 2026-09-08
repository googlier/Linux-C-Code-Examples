#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int number;
} Item;

typedef struct Node {
    Item item;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} List;

void initList(List* list) {
    list->head = NULL;
}

void addNode(List* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->item = item;
    newNode->next = list->head;
    list->head = newNode;
}

Item removeNode(List* list, int index) {
    if (list->head == NULL) {
        Item emptyItem = {0};
        return emptyItem;
    }

    Node* current = list->head;
    Node* previous = NULL;

    if (index == 0) {
        list->head = current->next;
        Item removedItem = current->item;
        free(current);
        return removedItem;
    }

    for (int i = 0; current != NULL && i < index; i++) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        Item emptyItem = {0};
        return emptyItem;
    }

    previous->next = current->next;
    Item removedItem = current->item;
    free(current);
    return removedItem;
}

int main() {
    srand(time(NULL));

    List list;
    initList(&list);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        Item item = {rand() % 100};
        addNode(&list, item);
    }

    printf("List after adding nodes:\n");
    Node* current = list.head;
    while (current != NULL) {
        printf("%d ", current->item.number);
        current = current->next;
    }
    printf("\n");

    int indexToRemove = rand() % ARRAY_SIZE;
    Item removedItem = removeNode(&list, indexToRemove);

    printf("List after removing node at index %d:\n", indexToRemove);
    current = list.head;
    while (current != NULL) {
        printf("%d ", current->item.number);
        current = current->next;
    }
    printf("\n");

    printf("Removed item: %d\n", removedItem.number);

    return 0;
}