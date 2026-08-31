#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int size;
} LinkedList;

void initList(LinkedList* list) {
    list->nodes = (Node*)malloc(SIZE * sizeof(Node));
    list->size = 0;
}

void addNode(LinkedList* list, int value) {
    if (list->size >= SIZE) {
        return;
    }
    list->nodes[list->size].data = value;
    list->size++;
}

void printList(LinkedList* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].data);
    }
    printf("\n");
}

void destroyList(LinkedList* list) {
    free(list->nodes);
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < SIZE; i++) {
        addNode(&list, rand() % 100);
    }

    printf("Original List: ");
    printList(&list);

    destroyList(&list);
    return 0;
}