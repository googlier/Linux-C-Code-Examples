#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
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

Item removeNode(List* list, int value) {
    Node* current = list->head;
    Node* previous = NULL;
    Item removedItem;

    while (current != NULL) {
        if (current->item.value == value) {
            removedItem = current->item;
            if (previous == NULL) {
                list->head = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            return removedItem;
        }
        previous = current;
        current = current->next;
    }

    Item nullItem = {0};
    return nullItem;
}

void printList(List* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->item.value);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(NULL));
    List list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        Item item = {rand() % 100};
        addNode(&list, item);
    }

    printf("Original list:\n");
    printList(&list);

    Item removed = removeNode(&list, 50);
    printf("Removed item: %d\n", removed.value);

    printf("List after removal:\n");
    printList(&list);

    return 0;
}