#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node *nodes;
    int size;
    int capacity;
} List;

void initList(List *list) {
    list->nodes = (Node *)malloc(sizeof(Node) * ARRAY_SIZE);
    list->size = 0;
    list->capacity = ARRAY_SIZE;
}

void addNode(List *list, int value) {
    if (list->size >= list->capacity) {
        list->capacity *= 2;
        list->nodes = (Node *)realloc(list->nodes, sizeof(Node) * list->capacity);
    }
    list->nodes[list->size].value = value;
    list->size++;
}

int removeNode(List *list, int index) {
    if (index < 0 || index >= list->size) {
        return -1;
    }
    int value = list->nodes[index].value;
    for (int i = index; i < list->size - 1; i++) {
        list->nodes[i] = list->nodes[i + 1];
    }
    list->size--;
    return value;
}

void freeList(List *list) {
    free(list->nodes);
}

void printList(List *list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    List list;
    initList(&list);
    for (int i = 0; i < 15; i++) {
        addNode(&list, rand() % 100);
    }
    printList(&list);
    for (int i = 0; i < 5; i++) {
        int index = rand() % list.size;
        removeNode(&list, index);
    }
    printList(&list);
    freeList(&list);
    return 0;
}