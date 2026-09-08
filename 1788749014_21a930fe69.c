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
    int count;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
    list->count = 0;
}

void appendItem(LinkedList* list, Item item) {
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
    list->count++;
}

Item getItemByIndex(LinkedList* list, int index) {
    if (index < 0 || index >= list->count) {
        exit(1);
    }
    Node* temp = list->head;
    for (int i = 0; i < index; i++) {
        temp = temp->next;
    }
    return temp->item;
}

void freeList(LinkedList* list) {
    Node* temp;
    while (list->head != NULL) {
        temp = list->head;
        list->head = list->head->next;
        free(temp);
    }
    list->count = 0;
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        Item item;
        item.value = rand() % 100;
        appendItem(&list, item);
    }

    printf("Item at index 5: %d\n", getItemByIndex(&list, 5).value);

    freeList(&list);

    return 0;
}