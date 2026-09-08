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
} List;

void add(List* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->item = item;
    newNode->next = list->head;
    list->head = newNode;
}

Item removeFirst(List* list) {
    if (list->head == NULL) {
        Item emptyItem = {0};
        return emptyItem;
    }
    Node* temp = list->head;
    Item item = temp->item;
    list->head = temp->next;
    free(temp);
    return item;
}

void printList(List* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->item.value);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(NULL));

    List myList;
    myList.head = NULL;

    for (int i = 0; i < 10; i++) {
        Item item = {rand() % 100};
        add(&myList, item);
    }

    printf("Original List:\n");
    printList(&myList);

    for (int i = 0; i < 5; i++) {
        Item removedItem = removeFirst(&myList);
        printf("Removed Item: %d\n", removedItem.value);
    }

    printf("Updated List:\n");
    printList(&myList);

    return 0;
}