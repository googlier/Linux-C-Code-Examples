#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

void initList(LinkedList *list) {
    list->head = NULL;
}

void insertNode(LinkedList *list, int data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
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

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < SIZE; i++) {
        int data = rand() % 100;
        insertNode(&list, data);
    }

    printList(&list);

    return 0;
}