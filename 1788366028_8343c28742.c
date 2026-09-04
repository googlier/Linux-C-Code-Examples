#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
} LinkedList;

void initialize(LinkedList *list) {
    list->head = NULL;
    list->tail = NULL;
}

void append(LinkedList *list, int data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (list->head == NULL) {
        list->head = list->tail = newNode;
    } else {
        list->tail->next = newNode;
        list->tail = newNode;
    }
}

void printList(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int n = rand() % MAX_NUM + 1;
    LinkedList list;
    initialize(&list);

    for (int i = 0; i < n; i++) {
        int value = rand() % MAX_NUM + 1;
        append(&list, value);
    }

    printf("Generated Linked List: ");
    printList(&list);

    return 0;
}