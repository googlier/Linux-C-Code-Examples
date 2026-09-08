#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[20];
} Item;

typedef struct Node {
    Item data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    int count;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
    list->count = 0;
}

void insertItem(LinkedList* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
    newNode->next = list->head;
    list->head = newNode;
    list->count++;
}

void displayList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("ID: %d, Name: %s\n", current->data.id, current->data.name);
        current = current->next;
    }
}

int main() {
    LinkedList list;
    initList(&list);

    Item item1 = {1, "Item1"};
    Item item2 = {2, "Item2"};

    insertItem(&list, item1);
    insertItem(&list, item2);

    displayList(&list);

    return 0;
}