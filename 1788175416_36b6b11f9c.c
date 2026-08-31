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
} List;

List* createList() {
    List* list = (List*)malloc(sizeof(List));
    list->nodes = (Node*)malloc(10 * sizeof(Node));
    list->size = 0;
    list->capacity = 10;
    return list;
}

void addNode(List* list, int value) {
    if (list->size == list->capacity) {
        list->capacity *= 2;
        list->nodes = (Node*)realloc(list->nodes, list->capacity * sizeof(Node));
    }
    list->nodes[list->size].value = value;
    list->size++;
}

void printList(List* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].value);
    }
    printf("\n");
}

void destroyList(List* list) {
    free(list->nodes);
    free(list);
}

int main() {
    srand(time(0));
    List* list = createList();

    for (int i = 0; i < 15; i++) {
        addNode(list, rand() % 100);
    }

    printList(list);

    destroyList(list);

    return 0;
}