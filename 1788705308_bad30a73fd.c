#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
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

void append(LinkedList* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
    newNode->next = NULL;
    if (list->tail == NULL) {
        list->head = list->tail = newNode;
    } else {
        list->tail->next = newNode;
        list->tail = newNode;
    }
}

Item removeLast(LinkedList* list) {
    if (list->head == NULL) {
        exit(1);
    }
    Item item = list->tail->data;
    if (list->head == list->tail) {
        free(list->head);
        list->head = list->tail = NULL;
    } else {
        Node* current = list->head;
        while (current->next != list->tail) {
            current = current->next;
        }
        free(list->tail);
        list->tail = current;
        list->tail->next = NULL;
    }
    return item;
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initLinkedList(&list);

    for (int i = 0; i < 10; i++) {
        Item item = {rand() % 100};
        append(&list, item);
    }

    while (list.head != NULL) {
        Item item = removeLast(&list);
        printf("Removed: %d\n", item.value);
    }

    return 0;
}