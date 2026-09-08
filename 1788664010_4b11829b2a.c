#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
} LinkedList;

void initList(LinkedList *list) {
    list->head = NULL;
    list->tail = NULL;
}

void append(LinkedList *list, int data) {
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

Node* removeNode(LinkedList *list, int data) {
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
            return current;
        }
        previous = current;
        current = current->next;
    }
    return NULL;
}

void freeList(LinkedList *list) {
    Node *current = list->head;
    Node *next;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
    list->tail = NULL;
}

int main() {
    LinkedList list;
    initList(&list);

    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        append(&list, rand() % 100);
    }

    printf("Original list: ");
    Node *current = list.head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");

    Node *removed = removeNode(&list, 42);
    if (removed != NULL) {
        printf("Removed node: %d\n", removed->data);
        free(removed);
    } else {
        printf("Node not found\n");
    }

    printf("Updated list: ");
    current = list.head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");

    freeList(&list);

    return 0;
}