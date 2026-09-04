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

Node* createNode(Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->item = item;
    newNode->next = NULL;
    return newNode;
}

void insert(LinkedList* list, Item item) {
    Node* newNode = createNode(item);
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

Item* search(LinkedList* list, int key) {
    Node* temp = list->head;
    while (temp != NULL) {
        if (temp->item.value == key) {
            return &temp->item.value;
        }
        temp = temp->next;
    }
    return NULL;
}

void destroyList(LinkedList* list) {
    Node* current = list->head;
    Node* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
}

int main() {
    srand(time(NULL));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < 10; i++) {
        Item item;
        item.value = rand() % 100;
        insert(&list, item);
    }

    int key = rand() % 100;
    Item* result = search(&list, key);

    if (result != NULL) {
        printf("Found item with value %d\n", *result);
    } else {
        printf("Item not found\n");
    }

    destroyList(&list);

    return 0;
}