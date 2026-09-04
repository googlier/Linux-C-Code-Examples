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

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->data.value);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < 5; i++) {
        Item item;
        item.value = rand() % 100;
        append(&list, item);
    }

    printList(&list);

    return 0;
}