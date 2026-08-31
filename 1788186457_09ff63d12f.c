#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data;
    int *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

void initLinkedList(LinkedList *list) {
    list->head = NULL;
}

void insertNode(LinkedList *list, int value) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
}

void printList(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

void freeList(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        Node *next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initLinkedList(&list);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        insertNode(&list, rand() % 100);
    }

    printList(&list);

    freeList(&list);

    return 0;
}