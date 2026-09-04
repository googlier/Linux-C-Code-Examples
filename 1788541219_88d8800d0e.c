#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node *nodes;
    int size;
    int capacity;
} List;

void initList(List *list) {
    list->nodes = (Node *)malloc(sizeof(Node) * 10);
    list->size = 0;
    list->capacity = 10;
}

void addNode(List *list, int value) {
    if (list->size == list->capacity) {
        list->capacity *= 2;
        list->nodes = (Node *)realloc(list->nodes, sizeof(Node) * list->capacity);
    }
    list->nodes[list->size].value = value;
    list->size++;
}

int getElement(List *list, int index) {
    if (index < 0 || index >= list->size) {
        printf("Index out of bounds\n");
        exit(1);
    }
    return list->nodes[index].value;
}

void freeList(List *list) {
    free(list->nodes);
}

int main() {
    srand(time(NULL));
    List list;
    initList(&list);

    for (int i = 0; i < 20; i++) {
        addNode(&list, rand() % 100);
    }

    printf("Element at index 5: %d\n", getElement(&list, 5));

    freeList(&list);

    return 0;
}