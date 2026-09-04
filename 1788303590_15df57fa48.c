#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data;
} Element;

typedef struct Node {
    Element elem;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

void initList(LinkedList *list) {
    list->head = NULL;
}

void insert(LinkedList *list, Element elem) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->elem = elem;
    newNode->next = list->head;
    list->head = newNode;
}

Element deleteFirst(LinkedList *list) {
    if (list->head == NULL) {
        Element empty = {0};
        return empty;
    }
    Node *temp = list->head;
    Element elem = temp->elem;
    list->head = temp->next;
    free(temp);
    return elem;
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < MAX; i++) {
        Element elem = {rand() % 100};
        insert(&list, elem);
    }

    printf("Deleted Element: %d\n", deleteFirst(&list).data);

    return 0;
}