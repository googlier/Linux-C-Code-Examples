#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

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

void append(LinkedList* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->item = item;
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

int search(LinkedList* list, int value) {
    Node* temp = list->head;
    while (temp != NULL) {
        if (temp->item.value == value) {
            return 1;
        }
        temp = temp->next;
    }
    return 0;
}

void displayList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->item.value);
        temp = temp->next;
    }
    printf("NULL\n");
}

void freeList(LinkedList* list) {
    Node* temp;
    while (list->head != NULL) {
        temp = list->head;
        list->head = list->head->next;
        free(temp);
    }
}

int main() {
    LinkedList list;
    initList(&list);

    Item items[MAX_SIZE];
    for (int i = 0; i < MAX_SIZE; i++) {
        items[i].value = rand() % 100;
        append(&list, items[i]);
    }

    printf("List elements: ");
    displayList(&list);

    int searchValue = rand() % 100;
    if (search(&list, searchValue)) {
        printf("Value %d found in the list\n", searchValue);
    } else {
        printf("Value %d not found in the list\n", searchValue);
    }

    freeList(&list);
    return 0;
}