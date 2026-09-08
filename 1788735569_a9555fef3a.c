#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node *head;
    Node *tail;
} LinkedList;

void initList(LinkedList *list) {
    list->head = NULL;
    list->tail = NULL;
}

void addNode(LinkedList *list, int data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    if (list->tail == NULL) {
        list->head = newNode;
        list->tail = newNode;
    } else {
        list->tail->next = newNode;
        list->tail = newNode;
    }
}

int removeNode(LinkedList *list, int data) {
    Node *current = list->head;
    Node *previous = NULL;
    while (current != NULL) {
        if (current->data == data) {
            if (previous == NULL) {
                list->head = current->next;
            } else {
                previous->next = current->next;
            }
            if (current == list->tail) {
                list->tail = previous;
            }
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
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        addNode(&list, rand() % 100);
    }

    printf("Original List: ");
    printList(&list);

    int removeData = rand() % 100;
    if (removeNode(&list, removeData)) {
        printf("Removed %d\n", removeData);
    } else {
        printf("%d not found in list\n", removeData);
    }

    printf("Modified List: ");
    printList(&list);

    return 0;
}