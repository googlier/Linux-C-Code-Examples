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

LinkedList* createLinkedList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
}

void addNode(LinkedList* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
    newNode->next = list->head;
    list->head = newNode;
}

Item removeNode(LinkedList* list, int value) {
    Node* temp = list->head;
    Node* prev = NULL;
    while (temp != NULL && temp->data.value != value) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        Item item = {0};
        return item;
    }
    if (prev == NULL) {
        list->head = temp->next;
    } else {
        prev->next = temp->next;
    }
    Item removedItem = temp->data;
    free(temp);
    return removedItem;
}

void freeLinkedList(LinkedList* list) {
    Node* current = list->head;
    Node* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    free(list);
}

int main() {
    srand(time(0));
    LinkedList* list = createLinkedList();
    for (int i = 0; i < 10; i++) {
        Item item = {rand() % 100};
        addNode(list, item);
    }
    printf("Original list:\n");
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data.value);
        current = current->next;
    }
    printf("\n");
    int valueToRemove = rand() % 100;
    Item removed = removeNode(list, valueToRemove);
    printf("Removed item: %d\n", removed.value);
    printf("List after removal:\n");
    current = list->head;
    while (current != NULL) {
        printf("%d ", current->data.value);
        current = current->next;
    }
    printf("\n");
    freeLinkedList(list);
    return 0;
}