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

void initList(List* list, int capacity) {
    list->nodes = (Node*)malloc(capacity * sizeof(Node));
    list->size = 0;
    list->capacity = capacity;
}

void addNode(List* list, int data) {
    if (list->size < list->capacity) {
        list->nodes[list->size].data = data;
        list->size++;
    }
}

void printList(List* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].data);
    }
    printf("\n");
}

void freeList(List* list) {
    free(list->nodes);
}

int main() {
    srand(time(NULL));
    List list;
    initList(&list, 10);
    for (int i = 0; i < 15; i++) {
        addNode(&list, rand() % 100);
    }
    printList(&list);
    freeList(&list);
    return 0;
}