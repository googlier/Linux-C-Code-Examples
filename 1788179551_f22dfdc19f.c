#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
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

void add(List* list, int data) {
    if (list->size == list->capacity) {
        list->capacity *= 2;
        list->nodes = (Node*)realloc(list->nodes, list->capacity * sizeof(Node));
    }
    list->nodes[list->size].data = data;
    list->size++;
}

void printList(List* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].data);
    }
    printf("\n");
}

void destroyList(List* list) {
    free(list->nodes);
    free(list);
}

int main() {
    srand(time(NULL));
    List* list = createList();
    for (int i = 0; i < 15; i++) {
        add(list, rand() % 100);
    }
    printList(list);
    destroyList(list);
    return 0;
}