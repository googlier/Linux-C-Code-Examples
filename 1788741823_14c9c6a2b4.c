#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int size;
} LinkedList;

void initList(LinkedList* list) {
    list->nodes = (Node*)malloc(sizeof(Node) * ARRAY_SIZE);
    list->size = 0;
}

void addNode(LinkedList* list, int value) {
    if (list->size < ARRAY_SIZE) {
        list->nodes[list->size].value = value;
        list->size++;
    }
}

int searchNode(LinkedList* list, int value) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i].value == value) {
            return i;
        }
    }
    return -1;
}

void freeList(LinkedList* list) {
    free(list->nodes);
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addNode(&list, rand() % 100);
    }

    int searchValue = rand() % 100;
    int index = searchNode(&list, searchValue);

    if (index != -1) {
        printf("Value %d found at index %d\n", searchValue, index);
    } else {
        printf("Value %d not found\n", searchValue);
    }

    freeList(&list);
    return 0;
}