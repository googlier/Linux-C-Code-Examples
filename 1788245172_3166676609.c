#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Item;

typedef struct Node {
    Item *data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

void initList(LinkedList *list) {
    list->head = NULL;
}

void addNode(LinkedList *list, int value) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = (Item *)malloc(sizeof(Item));
    newNode->data->value = value;
    newNode->next = list->head;
    list->head = newNode;
}

int removeNode(LinkedList *list, int value) {
    Node *current = list->head;
    Node *previous = NULL;
    while (current != NULL) {
        if (current->data->value == value) {
            if (previous == NULL) {
                list->head = current->next;
            } else {
                previous->next = current->next;
            }
            free(current->data);
            free(current);
            return 1;
        }
        previous = current;
        current = current->next;
    }
    return 0;
}

void printList(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        printf("%d ", current->data->value);
        current = current->next;
    }
    printf("\n");
}

int main() {
    LinkedList list;
    initList(&list);
    addNode(&list, 3);
    addNode(&list, 1);
    addNode(&list, 4);
    printList(&list);
    removeNode(&list, 3);
    printList(&list);
    return 0;
}