#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node *nodes;
    int count;
} LinkedList;

LinkedList* createLinkedList() {
    LinkedList *list = (LinkedList*)malloc(sizeof(LinkedList));
    list->nodes = NULL;
    list->count = 0;
    return list;
}

void insertNode(LinkedList *list, int value) {
    Node *node = (Node*)malloc(sizeof(Node));
    node->value = value;
    list->nodes = realloc(list->nodes, (list->count + 1) * sizeof(Node));
    list->nodes[list->count] = *node;
    list->count++;
}

void displayList(LinkedList *list) {
    for (int i = 0; i < list->count; i++) {
        printf("%d ", list->nodes[i].value);
    }
    printf("\n");
}

void freeList(LinkedList *list) {
    free(list->nodes);
    free(list);
}

int main() {
    LinkedList *list = createLinkedList();
    insertNode(list, 10);
    insertNode(list, 20);
    insertNode(list, 30);
    displayList(list);
    freeList(list);
    return 0;
}