#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int size;
    int capacity;
} LinkedList;

void initLinkedList(LinkedList* list) {
    list->nodes = (Node*)malloc(sizeof(Node) * 10);
    list->size = 0;
    list->capacity = 10;
}

void addNode(LinkedList* list, int value) {
    if (list->size == list->capacity) {
        list->capacity *= 2;
        list->nodes = (Node*)realloc(list->nodes, sizeof(Node) * list->capacity);
    }
    list->nodes[list->size].value = value;
    list->size++;
}

int getNode(LinkedList* list, int index) {
    if (index >= 0 && index < list->size) {
        return list->nodes[index].value;
    }
    return -1;
}

void freeLinkedList(LinkedList* list) {
    free(list->nodes);
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initLinkedList(&list);

    for (int i = 0; i < 20; i++) {
        addNode(&list, rand() % 100);
    }

    printf("List elements: ");
    for (int i = 0; i < list.size; i++) {
        printf("%d ", getNode(&list, i));
    }
    printf("\n");

    freeLinkedList(&list);
    return 0;
}