#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int count;
} LinkedList;

void initLinkedList(LinkedList* list) {
    list->nodes = (Node*)malloc(ARRAY_SIZE * sizeof(Node));
    list->count = 0;
}

void insertNode(LinkedList* list, int value) {
    if (list->count < ARRAY_SIZE) {
        list->nodes[list->count].value = value;
        list->count++;
    }
}

int searchNode(LinkedList* list, int value) {
    for (int i = 0; i < list->count; i++) {
        if (list->nodes[i].value == value) {
            return i;
        }
    }
    return -1;
}

void freeLinkedList(LinkedList* list) {
    free(list->nodes);
}

int main() {
    LinkedList list;
    initLinkedList(&list);

    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        insertNode(&list, rand() % 100);
    }

    int searchValue = rand() % 100;
    int index = searchNode(&list, searchValue);

    if (index != -1) {
        printf("Value %d found at index %d\n", searchValue, index);
    } else {
        printf("Value %d not found\n", searchValue);
    }

    freeLinkedList(&list);
    return 0;
}