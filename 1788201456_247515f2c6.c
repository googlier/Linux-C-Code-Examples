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

LinkedList* createLinkedList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->nodes = (Node*)malloc(ARRAY_SIZE * sizeof(Node));
    list->size = 0;
    return list;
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

void freeLinkedList(LinkedList* list) {
    free(list->nodes);
    free(list);
}

int main() {
    srand(time(NULL));
    LinkedList* list = createLinkedList();

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addNode(list, rand() % 100);
    }

    int searchValue = rand() % 100;
    int index = searchNode(list, searchValue);

    if (index != -1) {
        printf("Value %d found at index %d\n", searchValue, index);
    } else {
        printf("Value %d not found\n", searchValue);
    }

    freeLinkedList(list);

    return 0;
}