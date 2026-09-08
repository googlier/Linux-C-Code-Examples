#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR_LEN 100

typedef struct {
    char name[MAX_STR_LEN];
    int value;
} Item;

typedef struct Node {
    Item data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
} LinkedList;

void initLinkedList(LinkedList* list) {
    list->head = list->tail = NULL;
}

void addNode(LinkedList* list, Item data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    if (list->tail == NULL) {
        list->head = list->tail = newNode;
    } else {
        list->tail->next = newNode;
        list->tail = newNode;
    }
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%s: %d\n", current->data.name, current->data.value);
        current = current->next;
    }
}

int main() {
    srand(time(NULL));

    LinkedList list;
    initLinkedList(&list);

    for (int i = 0; i < 10; i++) {
        Item item;
        snprintf(item.name, MAX_STR_LEN, "Item%d", i);
        item.value = rand() % 100;
        addNode(&list, item);
    }

    printList(&list);

    return 0;
}