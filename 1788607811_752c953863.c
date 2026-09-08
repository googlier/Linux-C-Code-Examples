#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Item;

typedef struct Node {
    Item data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void add(LinkedList* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
    newNode->next = list->head;
    list->head = newNode;
}

Item removeFirst(LinkedList* list) {
    if (list->head == NULL) {
        Item empty = {0};
        return empty;
    }
    Node* temp = list->head;
    Item item = temp->data;
    list->head = list->head->next;
    free(temp);
    return item;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data.value);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    LinkedList list;
    initList(&list);

    Item items[] = {{1}, {2}, {3}, {4}, {5}};
    for (int i = 0; i < 5; i++) {
        add(&list, items[i]);
    }

    printList(&list);

    for (int i = 0; i < 5; i++) {
        Item removed = removeFirst(&list);
        printf("Removed: %d\n", removed.value);
    }

    return 0;
}