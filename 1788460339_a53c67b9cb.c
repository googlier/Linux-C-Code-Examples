#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node *nodes;
    int size;
    int capacity;
} LinkedList;

void initList(LinkedList *list, int capacity) {
    list->nodes = (Node *)malloc(capacity * sizeof(Node));
    list->size = 0;
    list->capacity = capacity;
}

void append(LinkedList *list, int value) {
    if (list->size == list->capacity) {
        list->capacity *= 2;
        list->nodes = (Node *)realloc(list->nodes, list->capacity * sizeof(Node));
    }
    list->nodes[list->size].value = value;
    list->size++;
}

int getElement(LinkedList *list, int index) {
    if (index < 0 || index >= list->size) {
        printf("Index out of bounds\n");
        exit(1);
    }
    return list->nodes[index].value;
}

void freeList(LinkedList *list) {
    free(list->nodes);
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list, 5);

    for (int i = 0; i < 10; i++) {
        append(&list, rand() % 100);
    }

    for (int i = 0; i < list.size; i++) {
        printf("Element at index %d: %d\n", i, getElement(&list, i));
    }

    freeList(&list);
    return 0;
}