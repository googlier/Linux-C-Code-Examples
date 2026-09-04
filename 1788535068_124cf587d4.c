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

void addNode(LinkedList* list, Item item) {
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

Item removeNode(LinkedList* list) {
    if (list->head == NULL) {
        Item emptyItem = {0};
        return emptyItem;
    }
    Node* temp = list->head;
    Item item = temp->item;
    list->head = list->head->next;
    free(temp);
    return item;
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->item.value);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < 10; i++) {
        Item item = {rand() % 100};
        addNode(&list, item);
    }

    printf("Original List: ");
    printList(&list);

    for (int i = 0; i < 5; i++) {
        Item removedItem = removeNode(&list);
        printf("Removed: %d\n", removedItem.value);
    }

    printf("Updated List: ");
    printList(&list);

    return 0;
}