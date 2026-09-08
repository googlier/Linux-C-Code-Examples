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
    Node* tail;
    int size;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

void insert(LinkedList* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->item = item;
    newNode->next = NULL;

    if (list->size == 0) {
        list->head = newNode;
        list->tail = newNode;
    } else {
        list->tail->next = newNode;
        list->tail = newNode;
    }
    list->size++;
}

void removeFirst(LinkedList* list) {
    if (list->size == 0) return;
    Node* temp = list->head;
    list->head = list->head->next;
    if (list->head == NULL) list->tail = NULL;
    free(temp);
    list->size--;
}

Item getFirst(LinkedList* list) {
    if (list->size == 0) {
        Item temp = {0};
        return temp;
    }
    return list->head->item;
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        Item item = {rand() % 100};
        insert(&list, item);
    }

    printf("First item: %d\n", getFirst(&list).value);
    removeFirst(&list);
    printf("First item after removal: %d\n", getFirst(&list).value);

    while (list.size > 0) {
        removeFirst(&list);
    }

    return 0;
}