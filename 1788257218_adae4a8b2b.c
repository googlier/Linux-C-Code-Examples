#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
} Item;

typedef struct Node {
    Item item;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
    list->tail = NULL;
}

void append(LinkedList* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->item = item;
    newNode->next = NULL;
    if (list->tail) {
        list->tail->next = newNode;
    }
    list->tail = newNode;
    if (!list->head) {
        list->head = newNode;
    }
}

Item removeFirst(LinkedList* list) {
    if (!list->head) {
        Item nullItem = {-1};
        return nullItem;
    }
    Node* temp = list->head;
    Item item = temp->item;
    list->head = list->head->next;
    if (!list->head) {
        list->tail = NULL;
    }
    free(temp);
    return item;
}

void displayList(LinkedList* list) {
    Node* current = list->head;
    while (current) {
        printf("%d -> ", current->item.data);
        current = current->next;
    }
    printf("NULL\n");
}

void reverseList(LinkedList* list) {
    Node* prev = NULL;
    Node* current = list->head;
    Node* next = NULL;
    while (current) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    list->tail = list->head;
    list->head = prev;
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < SIZE; i++) {
        Item item = {rand() % 100};
        append(&list, item);
    }

    printf("Original List:\n");
    displayList(&list);

    reverseList(&list);

    printf("Reversed List:\n");
    displayList(&list);

    Item firstItem = removeFirst(&list);
    printf("Removed first item: %d\n", firstItem.data);

    printf("List after removal:\n");
    displayList(&list);

    return 0;
}