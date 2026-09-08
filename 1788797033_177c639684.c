#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int value;
} Item;

typedef struct Node {
    Item item;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

void initList(LinkedList *list) {
    list->head = NULL;
}

void insertItem(LinkedList *list, Item item) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->item = item;
    newNode->next = list->head;
    list->head = newNode;
}

Item getItem(LinkedList *list, int index) {
    Node *current = list->head;
    int count = 0;
    while (current != NULL) {
        if (count == index) {
            return current->item;
        }
        current = current->next;
        count++;
    }
    Item item;
    item.value = -1; // Return -1 if index out of bounds
    return item;
}

void printList(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        printf("%d ", current->item.value);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < MAX; i++) {
        Item item;
        item.value = rand() % 1000;
        insertItem(&list, item);
    }

    printf("Original list: ");
    printList(&list);

    int index = rand() % MAX;
    Item foundItem = getItem(&list, index);
    if (foundItem.value != -1) {
        printf("Found item at index %d: %d\n", index, foundItem.value);
    } else {
        printf("Index out of bounds\n");
    }

    return 0;
}