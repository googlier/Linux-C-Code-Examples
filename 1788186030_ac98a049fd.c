#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

typedef struct Node {
    Item data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    int count;
} LinkedList;

void init(LinkedList *list) {
    list->head = list->tail = NULL;
    list->count = 0;
}

void add(LinkedList *list, Item item) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = item;
    newNode->next = NULL;
    if (list->tail != NULL) {
        list->tail->next = newNode;
    }
    list->tail = newNode;
    if (list->head == NULL) {
        list->head = newNode;
    }
    list->count++;
}

Item removeFirst(LinkedList *list) {
    if (list->head == NULL) {
        Item empty = {0};
        return empty;
    }
    Node *temp = list->head;
    Item item = temp->data;
    list->head = temp->next;
    if (list->head == NULL) {
        list->tail = NULL;
    }
    free(temp);
    list->count--;
    return item;
}

void display(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data.value);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    init(&list);

    for (int i = 0; i < 10; i++) {
        Item item = {rand() % 100};
        add(&list, item);
    }

    printf("Original List:\n");
    display(&list);

    Item removedItem = removeFirst(&list);
    printf("Removed Item: %d\n", removedItem.value);

    printf("Updated List:\n");
    display(&list);

    return 0;
}