#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int id;
    int value;
} Item;

typedef struct Node {
    Item data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    int size;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
    list->size = 0;
}

void addElement(LinkedList* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
    newNode->next = list->head;
    list->head = newNode;
    list->size++;
}

Item removeElement(LinkedList* list, int id) {
    Node* current = list->head;
    Node* previous = NULL;
    Item removedItem = (Item){-1, -1};

    while (current != NULL) {
        if (current->data.id == id) {
            if (previous == NULL) {
                list->head = current->next;
            } else {
                previous->next = current->next;
            }
            removedItem = current->data;
            free(current);
            list->size--;
            return removedItem;
        }
        previous = current;
        current = current->next;
    }
    return removedItem;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("ID: %d, Value: %d\n", current->data.id, current->data.value);
        current = current->next;
    }
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        Item item = (Item){i, rand() % 100};
        addElement(&list, item);
    }

    printf("Initial List:\n");
    printList(&list);

    int removeId = rand() % 10;
    Item removed = removeElement(&list, removeId);
    if (removed.id != -1) {
        printf("Removed Item: ID %d, Value %d\n", removed.id, removed.value);
    } else {
        printf("Item with ID %d not found\n", removeId);
    }

    printf("List after removal:\n");
    printList(&list);

    return 0;
}