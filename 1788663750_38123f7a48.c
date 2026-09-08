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
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void append(LinkedList* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
    newNode->next = NULL;

    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node* temp = list->head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

Item removeLast(LinkedList* list) {
    if (list->head == NULL) {
        Item emptyItem = {0};
        return emptyItem;
    }

    Node* temp = list->head;
    Node* prev = NULL;
    while (temp->next != NULL) {
        prev = temp;
        temp = temp->next;
    }

    Item item = temp->data;
    if (prev == NULL) {
        list->head = NULL;
    } else {
        prev->next = NULL;
    }
    free(temp);

    return item;
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->data.value);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(NULL));

    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        Item item = {rand() % 100};
        append(&list, item);
    }

    printf("Original List:\n");
    printList(&list);

    for (int i = 0; i < 5; i++) {
        Item removedItem = removeLast(&list);
        printf("Removed: %d\n", removedItem.value);
    }

    printf("List after removals:\n");
    printList(&list);

    return 0;
}