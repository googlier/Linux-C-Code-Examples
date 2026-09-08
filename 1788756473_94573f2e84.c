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
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void addNode(LinkedList* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->item = item;
    newNode->next = list->head;
    list->head = newNode;
}

Item removeNode(LinkedList* list) {
    if (list->head == NULL) {
        Item emptyItem = {0};
        return emptyItem;
    }
    Node* temp = list->head;
    Item removedItem = temp->item;
    list->head = temp->next;
    free(temp);
    return removedItem;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->item.value);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        Item item = {rand() % 100};
        addNode(&list, item);
    }

    printf("Original list: ");
    printList(&list);

    for (int i = 0; i < 5; i++) {
        Item removedItem = removeNode(&list);
        printf("Removed item: %d\n", removedItem.value);
    }

    printf("Updated list: ");
    printList(&list);

    return 0;
}